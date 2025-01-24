// src/catalog/instrument.h
#pragma once

#include "../reading.h"

namespace poller {

// Base for every device type. The engine only ever sees this interface;
// register maps and scaling live in the concrete classes.
struct instrument {
    virtual reading read(const point& p) = 0;
    virtual void write(const point& p, reading r) = 0;
    virtual ~instrument() = default;
};

}  // namespace poller
