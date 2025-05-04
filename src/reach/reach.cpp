// src/reach/reach.cpp
#include "reach.h"

namespace poller {

ReachTracker::ReachTracker(int64_t timeout_ms, std::shared_ptr<clock> clk)
    : timeout_ms_(timeout_ms), clock_(std::move(clk)) {}

void ReachTracker::mark(const std::string& instrument) {
    auto& s = states_[instrument];
    s.last_mono = clock_->now_ms();  // still wall clock here; final switches it
    s.seen = true;
}

// v2: compare each instrument's silence against the timeout and emit a
// transition when it crosses. A later mark() flips it back to Responding.
std::vector<reach_change> ReachTracker::sweep() {
    std::vector<reach_change> out;
    int64_t now = clock_->now_ms();
    for (auto& kv : states_) {
        auto& s = kv.second;
        if (!s.seen) {
            continue;
        }
        bool alive = (now - s.last_mono) <= timeout_ms_;
        reachability want =
            alive ? reachability::Responding : reachability::NotResponding;
        if (want != s.current) {
            s.current = want;
            out.push_back({kv.first, want, now});
        }
    }
    return out;
}

}  // namespace poller
