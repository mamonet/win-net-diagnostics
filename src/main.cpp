// src/main.cpp
#include <atomic>
#include <csignal>
#include <map>
#include <memory>
#include <string>

#include "catalog/registry.h"
#include "emit/emit.h"
#include "log.h"
#include "reach/reach.h"
#include "schedule/change.h"
#include "schedule/clock.h"
#include "schedule/scheduler.h"
#include "settings/settings.h"

using namespace poller;

namespace {
// Signal handlers must be trivial. Point at the running scheduler and flip it
// off; run() returns from its loop and main unwinds normally (RAII closes the
// zmq socket, etc.).
scheduler* g_sched = nullptr;

void on_signal(int /*sig*/) {
    if (g_sched != nullptr) {
        g_sched->stop();
    }
}
}  // namespace

int main(int argc, char** argv) {
    bool show_help = false;
    const std::string cfg_path = parse_cli(argc, argv, show_help);
    if (show_help) {
        return 0;
    }

    init_logging();
    const settings cfg = load_settings(cfg_path);
    if (!cfg.enabled) {
        LOG_INFO("poller disabled in {}, exiting", cfg_path);
        return 0;
    }

    // Instrument types register themselves into the default catalog.
    catalog& cat = default_catalog();

    // One instance per configured id. The bare setup drives a stub flow_meter.
    std::map<std::string, std::unique_ptr<instrument>> instruments;
    instruments["fm1"] = cat.create("flow_meter");

    auto clk = std::make_shared<system_clock>();
    Publisher pub(cfg.bus_address, cfg.bus_port);
    ChangeDetector change(0.5, 3);
    ReachTracker reach(3 * cfg.interval_ms, clk);

    auto reader = [&](const point& p) -> reading {
        auto it = instruments.find(p.instrument);
        reading r = it->second->read(p);
        reach.mark(p.instrument);
        return r;
    };

    auto sink = [&](const point& p, const reading& r) {
        if (change.update(p, r)) {
            pub.publish("change", make_change_event(p, r));
            LOG_INFO("change {}::{} = {}", p.instrument, p.name, r.value);
        }
        for (const auto& rc : reach.sweep()) {
            const bool up = rc.state == reachability::Responding;
            pub.publish("reach", make_reach_event(rc.instrument, up, rc.ts));
            LOG_WARN("reach {} -> {}", rc.instrument,
                     up ? "responding" : "not_responding");
        }
    };

    scheduler sched(cfg.interval_ms, reader, sink, clk);
    sched.watch(point{"fm1", "flow", 100});
    sched.watch(point{"fm1", "totalizer", 101});

    // Graceful shutdown: SIGINT/SIGTERM stop the loop instead of killing us
    // mid-tick, so the socket and instruments tear down cleanly.
    g_sched = &sched;
    std::signal(SIGINT, on_signal);
    std::signal(SIGTERM, on_signal);

    LOG_INFO("device-poller up: bus {}:{} interval {}ms, {} points",
             cfg.bus_address, cfg.bus_port, cfg.interval_ms, sched.watched());
    sched.run();

    g_sched = nullptr;
    LOG_INFO("device-poller stopped");
    return 0;
}
