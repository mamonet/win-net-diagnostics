// src/schedule/change.cpp
#include "change.h"

namespace poller {

std::string ChangeDetector::key(const point& p) {
    return p.instrument + "/" + std::to_string(p.reg);
}

bool ChangeDetector::update(const point& p, const reading& r) {
    auto& s = states_[key(p)];
    if (!s.seeded) {
        s.committed = r;
        s.seeded = true;
        return true;  // first sample seeds the baseline
    }
    if (r.value != s.committed.value) {
        s.committed = r;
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
