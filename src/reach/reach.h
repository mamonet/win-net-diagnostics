// src/reach/reach.h
#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../schedule/clock.h"

namespace poller {

enum class reachability { Responding, NotResponding };

struct reach_change {
    std::string instrument;
    reachability state;
    int64_t ts;  // wall-clock ms of the transition
};

// Tracks per-instrument last-response time and flips Responding/NotResponding
// when the gap crosses a timeout. Uses a monotonic clock for the gap so wall
// clock skew can't spuriously trip it.
class ReachTracker {
public:
    ReachTracker(int64_t timeout_ms, std::shared_ptr<clock> clk);

    void mark(const std::string& instrument);  // call when an instrument answers
    std::vector<reach_change> sweep();          // transitions since last sweep

private:
    struct state {
        int64_t last_mono = 0;
        reachability current = reachability::Responding;
        bool seen = false;
    };

    int64_t timeout_ms_;
    std::shared_ptr<clock> clock_;
    std::unordered_map<std::string, state> states_;
};

}  // namespace poller
