// final repo path: tests/test_reach.cpp
#include "reach/reach.h"
#include "schedule/clock.h"

#include <catch2/catch_all.hpp>

#include <cstdint>

namespace {

// hand-cranked clock so timeouts are exact and there are no real sleeps.
class fake_clock : public clock {
public:
    std::int64_t now_ms() const override { return t_; }
    void advance(std::int64_t d) { t_ += d; }

private:
    std::int64_t t_ = 0;
};

} // namespace

TEST_CASE("silence past timeout marks NotResponding", "[reach]") {
    fake_clock clk;
    ReachTracker rt(clk, /*timeout_ms=*/1000);
    rt.saw_response("dev-a"); // first contact at t=0

    clk.advance(1500); // past timeout
    auto evs = rt.sweep();
    REQUIRE(evs.size() == 1);
    CHECK(evs[0].instrument == "dev-a");
    CHECK(evs[0].state == Reachability::NotResponding);

    // still silent -> no duplicate event.
    clk.advance(500);
    CHECK(rt.sweep().empty());
}

TEST_CASE("a fresh response marks Responding", "[reach]") {
    fake_clock clk;
    ReachTracker rt(clk, 1000);
    rt.saw_response("dev-a");
    clk.advance(1500);
    rt.sweep(); // -> NotResponding

    clk.advance(10);
    rt.saw_response("dev-a"); // it came back
    auto evs = rt.sweep();
    REQUIRE(evs.size() == 1);
    CHECK(evs[0].state == Reachability::Responding);
}
