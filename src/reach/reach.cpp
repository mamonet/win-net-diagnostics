// src/reach/reach.cpp
#include "reach.h"

namespace poller {

ReachTracker::ReachTracker(int64_t timeout_ms, std::shared_ptr<clock> clk)
    : timeout_ms_(timeout_ms), clock_(std::move(clk)) {}

void ReachTracker::mark(const std::string& instrument) {
    auto& s = states_[instrument];
    // fix: measure the response gap with the monotonic clock. now_ms() jumps on
    // NTP steps / manual clock changes, which used to mark a live instrument
    // dead (or a dead one alive) for one sweep. Event timestamps still use wall
    // time; only the elapsed comparison is monotonic.
    s.last_mono = clock_->mono_ms();
    s.seen = true;
}

std::vector<reach_change> ReachTracker::sweep() {
    std::vector<reach_change> out;
    int64_t mono = clock_->mono_ms();
    int64_t wall = clock_->now_ms();
    for (auto& kv : states_) {
        auto& s = kv.second;
        if (!s.seen) {
            continue;
        }
        bool alive = (mono - s.last_mono) <= timeout_ms_;
        reachability want =
            alive ? reachability::Responding : reachability::NotResponding;
        if (want != s.current) {
            s.current = want;
            out.push_back({kv.first, want, wall});
        }
    }
    return out;
}

}  // namespace poller
