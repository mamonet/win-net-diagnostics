// src/reading.cpp
#include "reading.h"

#include <nlohmann/json.hpp>

namespace poller {

void to_json(nlohmann::json& j, const point& p) {
    j = nlohmann::json{{"instrument", p.instrument}, {"name", p.name}, {"reg", p.reg}};
}

void from_json(const nlohmann::json& j, point& p) {
    j.at("instrument").get_to(p.instrument);
    j.at("name").get_to(p.name);
    j.at("reg").get_to(p.reg);
}

void to_json(nlohmann::json& j, const reading& r) {
    j = nlohmann::json{{"value", r.value}, {"ts", r.ts}};
}

void from_json(const nlohmann::json& j, reading& r) {
    j.at("value").get_to(r.value);
    j.at("ts").get_to(r.ts);
}

}  // namespace poller
