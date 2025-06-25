// src/settings/settings.cpp
#include "settings.h"

#include <algorithm>
#include <cctype>
#include <string>

#include <inifile.h>

namespace poller {

namespace {
std::string lower(std::string v) {
    std::transform(v.begin(), v.end(), v.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return v;
}
}  // namespace

settings load_settings(const std::string& path) {
    settings s;
    ini::IniFile ini;
    ini.load(path);

    const auto& sec = ini["poller"];
    if (sec.find("enabled") != sec.end()) {
        // fix: honor enabled=0 as a real off switch. as<bool> on the raw string
        // "0" isn't reliable across ini backends, so normalize explicitly; main
        // exits cleanly when this comes back false.
        const std::string v = lower(sec.at("enabled").as<std::string>());
        s.enabled = !(v == "0" || v == "false" || v == "no" || v.empty());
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
