// src/reading.h
#pragma once

#include <cstdint>
#include <string>

#include <nlohmann/json_fwd.hpp>

namespace poller {

// A point identifies one readable/writable value on a bus.
struct point {
    std::string instrument;  // instrument id in the catalog
    std::string name;        // human name for the value
    int reg = 0;             // register / address on the device
};

// One sample: value plus a millisecond timestamp.
struct reading {
    double value = 0.0;
    int64_t ts = 0;  // epoch ms
};

// json glue (defined in reading.cpp), found by ADL.
void to_json(nlohmann::json& j, const point& p);
void from_json(const nlohmann::json& j, point& p);
void to_json(nlohmann::json& j, const reading& r);
void from_json(const nlohmann::json& j, reading& r);

}  // namespace poller
