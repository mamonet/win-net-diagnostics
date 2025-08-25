// final repo path: stub/fake_instrument.cpp
// No-hardware instrument: synthesises values so the engine runs with nothing on the bus.
#include "catalog/instrument.h"
#include "catalog/registry.h"
#include "reading.h"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>

namespace {

// Fake device with a handful of registers. Drift + interval are tunable via env so a
// test/demo can make it look busy or quiet without a rebuild.
class fake_instrument : public instrument {
public:
    fake_instrument() {
        if (const char* d = std::getenv("FAKE_DRIFT"))
            drift_ = std::atof(d);
        if (const char* i = std::getenv("FAKE_INTERVAL_MS"))
            interval_ms_ = std::atoll(i);
    }

    reading read(const point& p) override {
        // quantise time to the read interval so values only move once per tick.
        double tick = interval_ms_ > 0 ? std::floor(now_ms() / double(interval_ms_)) : now_ms();
        double base = 10.0 * (p.reg + 1);
        double wobble = drift_ * std::sin(tick + p.reg);
        // fix: reading is a value (double) + int64 ts, not stringified — no more std::to_string.
        return reading{base + wobble, now_ms()};
    }

    void write(const point&, reading) override {
        // stub sink; nothing to actuate.
    }

private:
    double drift_ = 1.0;
    std::int64_t interval_ms_ = 1000;

    static std::int64_t now_ms() {
        using namespace std::chrono;
        return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
    }
};

REGISTER_INSTRUMENT("fake", [] { return std::make_unique<fake_instrument>(); });

} // namespace
