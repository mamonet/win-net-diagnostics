// src/log.h
#pragma once

#include <cstdlib>

#include <spdlog/spdlog.h>

namespace poller {

// Set the spdlog level from the LOG_LEVEL env var (trace..off), default info.
inline void init_logging() {
    const char* lvl = std::getenv("LOG_LEVEL");
    spdlog::set_level(spdlog::level::from_str(lvl ? lvl : "info"));
    spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
}

}  // namespace poller

#define LOG_INFO(...) spdlog::info(__VA_ARGS__)
#define LOG_WARN(...) spdlog::warn(__VA_ARGS__)
#define LOG_ERROR(...) spdlog::error(__VA_ARGS__)
#define LOG_DEBUG(...) spdlog::debug(__VA_ARGS__)
