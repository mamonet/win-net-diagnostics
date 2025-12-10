// final repo path: tests/test_scheduler.cpp
#include "reading.h"
#include "schedule/clock.h"
#include "schedule/scheduler.h"

#include <catch2/catch_all.hpp>

#include <cstdint>

namespace {

class fake_clock : public clock {
public:
    std::int64_t now_ms() const override { return t_; }
    void advance(std::int64_t d) { t_ += d; }

private:
    std::int64_t t_ = 0;
};

} // namespace

TEST_CASE("watched point fires once per interval", "[scheduler]") {
    fake_clock clk;
    Scheduler sch(clk, /*interval_ms=*/1000);

    point watched{"fake", "flow", 0};
    sch.watch(watched);

    CHECK(sch.due().empty()); // t=0, nothing elapsed yet

    clk.advance(1000);
    auto d1 = sch.due();
    REQUIRE(d1.size() == 1);
    CHECK(d1[0].name == "flow");

    clk.advance(500);
    CHECK(sch.due().empty()); // half an interval -> not yet

    clk.advance(500);
    CHECK(sch.due().size() == 1);
}

TEST_CASE("unwatched points are skipped", "[scheduler]") {
    fake_clock clk;
    Scheduler sch(clk, 1000);

    point a{"fake", "flow", 0};
    point b{"fake", "temp", 1};
    sch.watch(a);
    sch.watch(b);
    sch.unwatch(b);

    clk.advance(1000);
    auto d = sch.due();
    REQUIRE(d.size() == 1);
    CHECK(d[0].name == "flow");
}
