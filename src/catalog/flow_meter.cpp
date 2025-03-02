// src/catalog/flow_meter.cpp
#include "flow_meter.h"

#include <chrono>
#include <cstdint>

#include "registry.h"

namespace poller {

namespace {
// Pretend bus read. A real driver would hit the field bus here.
int32_t read_raw(int reg) {
    // TODO: replace with the actual bus transaction
    return reg * 10;
}

int64_t now_ms() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
}
}  // namespace

reading flow_meter::read(const point& p) {
    int32_t raw = read_raw(p.reg);
    // fix: offset is an engineering-unit bias, so scale the raw count first and
    // then add the offset. The v1 order (raw + offset) * scale scaled the bias
    // too, which drifted the reading as scale_ changed.
    double value = raw * scale_ + offset_;
    return reading{value, now_ms()};
}

void flow_meter::write(const point& p, reading r) {
    // invert in the matching order: subtract offset, then unscale
    int32_t raw = static_cast<int32_t>((r.value - offset_) / scale_);
    (void)p;
    (void)raw;
    // TODO: push raw to the bus
}

}  // namespace poller

REGISTER_INSTRUMENT("flow_meter", flow_meter)
