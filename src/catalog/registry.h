// src/catalog/registry.h
#pragma once

#include <memory>
#include <string>

#include "catalog.h"

namespace poller {

// Process-wide default catalog. Instrument translation units register into
// this at static-init time via REGISTER_INSTRUMENT.
catalog& default_catalog();

// Registers on construction. Declare one static instance per instrument type.
struct registrar {
    registrar(const std::string& key, catalog::factory f) {
        default_catalog().add(key, std::move(f));
    }
};

}  // namespace poller

// Drop this at file scope in an instrument .cpp to self-register the type.
#define REGISTER_INSTRUMENT(key, Type)                                   \
    namespace {                                                          \
    const ::poller::registrar _reg_##Type{key, [] {                      \
                                               return std::make_unique<  \
                                                   Type>();              \
                                           }};                           \
    }
