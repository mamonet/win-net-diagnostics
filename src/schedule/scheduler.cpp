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
    running_ = true;
    while (running_) {
        tick();
        std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms_));
    }
}

void scheduler::stop() {
    running_ = false;
}

}  // namespace poller
