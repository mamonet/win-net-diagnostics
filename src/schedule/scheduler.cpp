// src/schedule/scheduler.cpp
#include "scheduler.h"

#include <chrono>
#include <thread>

namespace poller {

scheduler::scheduler(int interval_ms, reader r, sink s, std::shared_ptr<clock> clk)
    : interval_ms_(interval_ms),
      read_(std::move(r)),
      sink_(std::move(s)),
      clock_(std::move(clk)) {}

size_t scheduler::tick() {
    for (const auto& p : points_) {
        reading rd = read_(p);
        sink_(p, rd);
    }
    return points_.size();
}

void scheduler::run() {
    // refactor: cadence is driven by the injected clock instead of raw
    // this_thread timing, so a test can pass a fake clock and step mono_ms()
    // to run exact ticks with no real waiting. We keep a fixed schedule and
    // catch up if a tick slips past its slot.
    running_ = true;
    int64_t next = clock_->mono_ms();
    while (running_) {
        int64_t now = clock_->mono_ms();
        if (now >= next) {
            tick();
            next += interval_ms_;
            if (next < now) {
                next = now + interval_ms_;  // fell behind; resync
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void scheduler::stop() {
    running_ = false;
}

}  // namespace poller
