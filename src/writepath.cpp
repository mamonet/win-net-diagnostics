// src/writepath.cpp
#include <string>

#include <nlohmann/json.hpp>

#include "catalog/catalog.h"
#include "emit/emit.h"
#include "log.h"
#include "reading.h"

namespace poller {

// Route a write to the right instrument via the catalog, then publish an ack.
// type_key selects the instrument class; the same point/reading go to the bus.
void route_write(const catalog& cat, Publisher& pub, const std::string& type_key,
                 const point& p, const reading& r) {
    auto inst = cat.create(type_key);
    inst->write(p, r);
    LOG_DEBUG("write {}::{} = {}", p.instrument, p.name, r.value);

    nlohmann::json ack{
        {"type", "write_ack"}, {"instrument", p.instrument}, {"name", p.name},
        {"reg", p.reg},        {"value", r.value},           {"ts", r.ts},
    };
    pub.publish("write_ack", ack);
}

}  // namespace poller
