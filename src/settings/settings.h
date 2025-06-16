// src/settings/settings.h
#pragma once

#include <string>

namespace poller {

struct settings {
    bool enabled = true;
    std::string bus_address = "127.0.0.1";
    int bus_port = 7777;
    int interval_ms = 1000;
};

// Load from a poller.ini (inifile-cpp). Missing keys keep the defaults above.
settings load_settings(const std::string& path);

// Parse argv for -c <ini>; returns the config path. Sets show_help when asked.
std::string parse_cli(int argc, char** argv, bool& show_help);

}  // namespace poller
