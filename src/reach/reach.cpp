// src/reach/reach.cpp
#include "reach.h"

namespace poller {

ReachTracker::ReachTracker(int64_t timeout_ms, std::shared_ptr<clock> clk)
    : timeout_ms_(timeout_ms), clock_(std::move(clk)) {}

void ReachTracker::mark(const std::string& instrument) {
    auto& s = states_[instrument];
    s.last_mono = clock_->now_ms();  // v1: plain wall clock
    s.seen = true;
}

// v1: just record the last-response time. Drop/recover events land in v2.
std::vector<reach_change> ReachTracker::sweep() {
    return {};
}

}  // namespace poller
