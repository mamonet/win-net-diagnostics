// src/catalog/catalog.h
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

#include "instrument.h"

namespace poller {

// Type-key -> factory registry. Each instrument type registers a factory once;
// the engine creates instances by key without knowing the concrete type.
class catalog {
public:
    using factory = std::function<std::unique_ptr<instrument>()>;

    void add(const std::string& key, factory f);
    std::unique_ptr<instrument> create(const std::string& key) const;
    bool has(const std::string& key) const;

private:
    std::unordered_map<std::string, factory> factories_;
};

}  // namespace poller
