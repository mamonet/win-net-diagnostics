// src/catalog/flow_meter.h
#pragma once

#include "instrument.h"

namespace poller {

// Example concrete instrument. Holds its own register map and scaling. With no
// hardware wired it returns a synthetic value so the engine can run bare.
class flow_meter : public instrument {
public:
    reading read(const point& p) override;
    void write(const point& p, reading r) override;

private:
    // raw register count <-> engineering units
    double scale_ = 0.1;   // units per count
    double offset_ = 2.0;  // engineering-unit bias
};

}  // namespace poller
