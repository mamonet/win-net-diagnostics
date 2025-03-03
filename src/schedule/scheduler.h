// src/schedule/scheduler.h
#pragma once

#include <atomic>
#include <functional>
#include <memory>
#include <vector>

#include "../reading.h"
#include "clock.h"

namespace poller {

// Reads a set of watched points every interval_ms and hands each fresh reading
// to a sink. Timing comes from a clock so tests can step it deterministically.
class scheduler {
public:
    using reader = std::function<reading(const point&)>;
    using sink = std::function<void(const point&, const reading&)>;

    scheduler(int interval_ms, reader r, sink s, std::shared_ptr<clock> clk);

    void watch(const point& p);    // enable watching (idempotent)
    void unwatch(const point& p);  // disable watching

    size_t tick();  // one pass over the watched points; returns count read

    void run();   // blocking loop until stop()
    void stop();  // ask run() to return

    int interval_ms() const { return interval_ms_; }
    size_t watched() const { return points_.size(); }

private:
    int interval_ms_;
    reader read_;
    sink sink_;
    std::shared_ptr<clock> clock_;
    std::vector<point> points_;
    std::atomic<bool> running_{false};
};

}  // namespace poller
