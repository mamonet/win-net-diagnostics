// src/schedule/change.cpp
#include "change.h"

#include <cmath>

namespace poller {

std::string ChangeDetector::key(const point& p) {
    return p.instrument + "/" + std::to_string(p.reg);
}

bool ChangeDetector::update(const point& p, const reading& r) {
    auto& s = states_[key(p)];
    if (!s.seeded) {
        s.committed = r;
        s.candidate = r;
        s.seeded = true;
        return true;  // first sample seeds the baseline
    }

    // fix: debounce noisy signals. A move only commits when it clears min_delta_
    // from the committed value AND holds near a new level for stable_samples_
    // readings. Without this a jittery signal fired an event every tick.
    if (std::abs(r.value - s.committed.value) < min_delta_) {
        s.stable = 0;  // back inside the deadband; drop any pending move
        return false;
    }
    if (std::abs(r.value - s.candidate.value) <= min_delta_) {
        s.stable++;
    } else {
        s.candidate = r;
        s.stable = 1;
    }
    if (s.stable >= stable_samples_) {
        s.committed = r;
        s.stable = 0;
        return true;
    }
    return false;
}

bool ChangeDetector::last(const point& p, reading& out) const {
    auto it = states_.find(key(p));
    if (it == states_.end() || !it->second.seeded) {
        return false;
    }
    out = it->second.committed;
    return true;
}

}  // namespace poller
