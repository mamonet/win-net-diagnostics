// src/units.cpp
#include <string>

namespace poller {
namespace units {

// Linear conversions used when normalizing engineering units.
double c_to_f(double c) { return c * 9.0 / 5.0 + 32.0; }
double f_to_c(double f) { return (f - 32.0) * 5.0 / 9.0; }

double lpm_to_m3h(double lpm) { return lpm * 0.06; }  // litres/min -> m^3/h
double m3h_to_lpm(double m3h) { return m3h / 0.06; }

double bar_to_kpa(double bar) { return bar * 100.0; }
double kpa_to_bar(double kpa) { return kpa / 100.0; }

// Dispatch by unit pair. Unknown pairs pass the value through unchanged.
double convert(double v, const std::string& from, const std::string& to) {
    if (from == to) return v;
    if (from == "C" && to == "F") return c_to_f(v);
    if (from == "F" && to == "C") return f_to_c(v);
    if (from == "lpm" && to == "m3h") return lpm_to_m3h(v);
    if (from == "m3h" && to == "lpm") return m3h_to_lpm(v);
    if (from == "bar" && to == "kPa") return bar_to_kpa(v);
    if (from == "kPa" && to == "bar") return kpa_to_bar(v);
    return v;  // TODO: flag unknown conversions instead of silently passing
}

}  // namespace units
}  // namespace poller
