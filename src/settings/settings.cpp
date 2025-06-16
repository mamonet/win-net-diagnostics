// src/settings/settings.cpp
#include "settings.h"

#include <inifile.h>

namespace poller {

settings load_settings(const std::string& path) {
    settings s;
    ini::IniFile ini;
    ini.load(path);

    const auto& sec = ini["poller"];
    if (sec.find("enabled") != sec.end()) {
        s.enabled = sec.at("enabled").as<bool>();
    }
    if (sec.find("bus_address") != sec.end()) {
        s.bus_address = sec.at("bus_address").as<std::string>();
    }
    if (sec.find("bus_port") != sec.end()) {
        s.bus_port = sec.at("bus_port").as<int>();
    }
    if (sec.find("interval_ms") != sec.end()) {
        s.interval_ms = sec.at("interval_ms").as<int>();
    }
    return s;
}

}  // namespace poller
