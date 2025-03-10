// src/schedule/watch.cpp
#include <algorithm>

#include "scheduler.h"

namespace poller {

namespace {
bool same_point(const point& a, const point& b) {
    return a.instrument == b.instrument && a.reg == b.reg;
}
}  // namespace

void scheduler::watch(const point& p) {
    auto hit = [&](const point& q) { return same_point(q, p); };
    if (std::none_of(points_.begin(), points_.end(), hit)) {
        points_.push_back(p);
    }
}

void scheduler::unwatch(const point& p) {
    points_.erase(
        std::remove_if(points_.begin(), points_.end(),
                       [&](const point& q) { return same_point(q, p); }),
        points_.end());
}

}  // namespace poller
