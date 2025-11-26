// src/status_log.cpp
#include <cstddef>

#include "log.h"

namespace poller {

// Periodic one-line status. Stays quiet while nothing responds so a dead bus
// doesn't flood the log; logs the warning once, then clears and resumes normal
// status output as soon as an instrument answers again.
class StatusLog {
public:
    void report(std::size_t responding, std::size_t total) {
        if (responding == 0) {
            if (!silent_) {
                LOG_WARN("no instruments responding ({} configured)", total);
                silent_ = true;
            }
            return;
        }
        silent_ = false;
        LOG_INFO("status: {}/{} instruments responding", responding, total);
    }

private:
    bool silent_ = false;
};

}  // namespace poller
