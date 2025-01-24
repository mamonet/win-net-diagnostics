// src/catalog/catalog.cpp
#include "catalog.h"

#include <stdexcept>

#include "registry.h"

namespace poller {

void catalog::add(const std::string& key, factory f) {
    factories_[key] = std::move(f);
}

std::unique_ptr<instrument> catalog::create(const std::string& key) const {
    auto it = factories_.find(key);
    if (it == factories_.end()) {
        throw std::runtime_error("catalog: unknown instrument type '" + key + "'");
    }
    return it->second();
}

bool catalog::has(const std::string& key) const {
    return factories_.find(key) != factories_.end();
}

catalog& default_catalog() {
    static catalog instance;
    return instance;
}

}  // namespace poller
