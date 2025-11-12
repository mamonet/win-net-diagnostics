// final repo path: tests/test_change.cpp
#include "reading.h"
#include "schedule/change.h"

#include <catch2/catch_all.hpp>

namespace {
point pt() { return point{"fake", "flow", 0}; }
} // namespace

TEST_CASE("no event when the value is unchanged", "[change]") {
    ChangeDetector det(/*threshold=*/0.5);
    CHECK(det.feed(pt(), reading{10.0, 1}).has_value()); // first sample always fires
    CHECK_FALSE(det.feed(pt(), reading{10.0, 2}).has_value());
}

TEST_CASE("event on a real move", "[change]") {
    ChangeDetector det(0.5);
    det.feed(pt(), reading{10.0, 1});
    auto ev = det.feed(pt(), reading{20.0, 2});
    REQUIRE(ev.has_value());
    CHECK(ev->value == Approx(20.0));
}

TEST_CASE("debounce suppresses noise under threshold", "[change]") {
    ChangeDetector det(1.0);
    det.feed(pt(), reading{10.0, 1});
    // sub-threshold jitter around the baseline -> no events.
    CHECK_FALSE(det.feed(pt(), reading{10.4, 2}).has_value());
    CHECK_FALSE(det.feed(pt(), reading{9.7, 3}).has_value());
    // crossing the threshold finally fires.
    CHECK(det.feed(pt(), reading{11.5, 4}).has_value());
}
