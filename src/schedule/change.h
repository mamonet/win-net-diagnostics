// src/schedule/change.h
#pragma once

#include <string>
#include <unordered_map>

#include "../reading.h"

namespace poller {

// Tracks the last value per point and reports when it actually moves. Debounced
// so a noisy signal doesn't fire on every tick.
class ChangeDetector {
public:
    ChangeDetector() = default;
    ChangeDetector(double min_delta, int stable_samples)
        : min_delta_(min_delta), stable_samples_(stable_samples) {}

    // True when this reading counts as a committed change.
    bool update(const point& p, const reading& r);

    // Last committed value for a point, if we have one.
    bool last(const point& p, reading& out) const;

private:
    struct state {
        reading committed;  // last value we fired on
        reading candidate;  // pending new level
        int stable = 0;     // consecutive samples near candidate
        bool seeded = false;
    };

    std::unordered_map<std::string, state> states_;
    double min_delta_ = 0.0;
    int stable_samples_ = 1;

    static std::string key(const point& p);
};

}  // namespace poller
