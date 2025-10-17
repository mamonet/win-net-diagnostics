// src/regmap.cpp
#include <string>
#include <vector>

namespace poller {

// One register-map entry: a named register plus its valid address range.
struct reg_entry {
    std::string name;
    int reg;
    int min_reg;
    int max_reg;
};

// Validate a register map: every register sits inside its declared range and
// names are unique. Returns the first error message, or empty on success.
std::string validate_regmap(const std::vector<reg_entry>& map) {
    std::vector<std::string> seen;
    seen.reserve(map.size());
    for (const auto& e : map) {
        if (e.reg < e.min_reg || e.reg > e.max_reg) {
            return "register '" + e.name + "' out of range [" +
                   std::to_string(e.min_reg) + ", " + std::to_string(e.max_reg) +
                   "]";
        }
        for (const auto& n : seen) {
            if (n == e.name) {
                return "duplicate register name '" + e.name + "'";
            }
        }
        seen.push_back(e.name);
    }
    return {};
}

}  // namespace poller
