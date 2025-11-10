// final repo path: tests/test_catalog.cpp
#include "catalog/catalog.h"
#include "catalog/instrument.h"
#include "reading.h"

#include <catch2/catch_all.hpp>

#include <memory>

namespace {

// minimal instrument so the test doesn't depend on the stub TU.
class const_instrument : public instrument {
public:
    reading read(const point&) override { return reading{42.0, 7}; }
    void write(const point&, reading) override {}
};

} // namespace

TEST_CASE("catalog creates a registered type", "[catalog]") {
    catalog cat;
    cat.add("const", [] { return std::make_unique<const_instrument>(); });

    auto inst = cat.create("const");
    REQUIRE(inst != nullptr);

    point p{"const", "temp", 0};
    reading r = inst->read(p);
    CHECK(r.value == Approx(42.0));
    CHECK(r.ts == 7);
}

TEST_CASE("unknown type is an error", "[catalog]") {
    catalog cat;
    CHECK_THROWS(cat.create("nope"));
}

TEST_CASE("stub instrument yields a value", "[catalog][stub]") {
    // the stub self-registers into the process catalog on load.
    catalog cat = catalog::registered();
    auto inst = cat.create("fake");
    REQUIRE(inst != nullptr);

    point p{"fake", "flow", 2};
    reading r = inst->read(p);
    CHECK(std::isfinite(r.value));
    CHECK(r.ts > 0);
}
