#pragma once

#include "eode/types.hpp"

#include <string>
#include <vector>

namespace eode {

struct MarketReadResult {
    bool ok = false;
    std::string reason;
    std::vector<MarketInterval> intervals;
};

class MarketIntervalCsvReader {
public:
    MarketReadResult read_file(const std::string& path) const;
};

}  // namespace eode
