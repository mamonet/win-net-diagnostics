// src/schedule/clock.h
#pragma once

#include <chrono>
#include <cstdint>

namespace poller {

// Time source seam so the scheduler and reach tracker can be driven by a fake
// clock in tests. now_ms is wall time; mono_ms is monotonic for elapsed math.
struct clock {
    virtual int64_t now_ms() = 0;
    virtual int64_t mono_ms() = 0;
    virtual ~clock() = default;
};

struct system_clock : clock {
    int64_t now_ms() override {
        using namespace std::chrono;
        return duration_cast<milliseconds>(
                   std::chrono::system_clock::now().time_since_epoch())
            .count();
    }
    int64_t mono_ms() override {
        using namespace std::chrono;
        return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
    }
};

}  // namespace poller
