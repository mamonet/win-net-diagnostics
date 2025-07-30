// final repo path: stub/fake_instrument.cpp
// No-hardware instrument: synthesises values so the engine runs with nothing on the bus.
#include "catalog/instrument.h"
#include "catalog/registry.h"
#include "reading.h"

#include <chrono>
#include <cmath>
#include <string>

namespace {

// Fake device with a handful of registers. Values are made up but stable-ish per reg.
class fake_instrument : public instrument {
public:
    reading read(const point& p) override {
        // deterministic-ish per register so reads look like a live sensor.
        double base = 10.0 * (p.reg + 1);
        double wobble = std::sin(seconds() + p.reg);
        std::string value = std::to_string(base + wobble);
        return {value, std::to_string(now_ms())};
    }

    void write(const point&, reading) override {
        // stub sink; nothing to actuate.
    }

private:
    static double seconds() {
        using namespace std::chrono;
        return duration<double>(steady_clock::now().time_since_epoch()).count();
    }
    static long long now_ms() {
        using namespace std::chrono;
        return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
    }
};

REGISTER_INSTRUMENT("fake", [] { return std::make_unique<fake_instrument>(); });

} // namespace
