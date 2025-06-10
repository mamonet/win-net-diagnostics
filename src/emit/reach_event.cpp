// src/emit/reach_event.cpp
#include <nlohmann/json.hpp>

#include "emit.h"

namespace poller {

// reachability payload
nlohmann::json make_reach_event(const std::string& instrument, bool responding,
                                int64_t ts) {
    return nlohmann::json{
        {"type", "reach"},
        {"instrument", instrument},
        {"state", responding ? "responding" : "not_responding"},
        {"ts", ts},
    };
}

}  // namespace poller
