// final repo path: tests/test_settings.cpp
#include "settings/settings.h"

#include <catch2/catch_all.hpp>

#include <string>

TEST_CASE("parse a poller.ini blob", "[settings]") {
    const std::string ini =
        "enabled=1\n"
        "bus_address=127.0.0.1\n"
        "bus_port=7777\n"
        "interval_ms=1000\n";

    settings s = parse_settings(ini);
    CHECK(s.enabled);
    CHECK(s.bus_address == "127.0.0.1");
    CHECK(s.bus_port == 7777);
    CHECK(s.interval_ms == 1000);
}

TEST_CASE("enabled=0 signals exit", "[settings]") {
    settings s = parse_settings("enabled=0\nbus_port=7777\n");
    CHECK_FALSE(s.enabled);
}
