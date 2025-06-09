// src/emit/change_event.cpp
#include <nlohmann/json.hpp>

#include "emit.h"

namespace poller {

// value-change payload
nlohmann::json make_change_event(const point& p, const reading& r) {
    return nlohmann::json{
        {"type", "change"},
        {"instrument", p.instrument},
        {"name", p.name},
        {"reg", p.reg},
        {"value", r.value},
        {"ts", r.ts},
    };
}

}  // namespace poller
