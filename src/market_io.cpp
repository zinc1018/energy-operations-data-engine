#include "eode/market_io.hpp"

#include <fstream>
#include <sstream>
#include <vector>

namespace eode {

namespace {

std::vector<std::string> split_csv_line(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;

    while (std::getline(stream, field, ',')) {
        fields.push_back(field);
    }

    return fields;
}

bool parse_interval_row(const std::vector<std::string>& fields, MarketInterval& interval) {
    if (fields.size() != 6) {
        return false;
    }

    interval.timestamp_epoch_s = std::stoll(fields[0]);
    interval.site_demand_kw = std::stod(fields[1]);
    interval.local_generation_kw = std::stod(fields[2]);
    interval.market_price_per_mwh = std::stod(fields[3]);
    interval.import_limit_kw = std::stod(fields[4]);
    interval.export_limit_kw = std::stod(fields[5]);
    return true;
}

}  // namespace

MarketReadResult MarketIntervalCsvReader::read_file(const std::string& path) const {
    std::ifstream input(path);
    if (!input) {
        return {false, "unable to open csv file", {}};
    }

    std::string line;
    if (!std::getline(input, line)) {
        return {false, "csv file is empty", {}};
    }

    const std::vector<std::string> header = split_csv_line(line);
    if (header.size() != 6) {
        return {false, "unexpected csv header shape", {}};
    }

    std::vector<MarketInterval> intervals;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        const std::vector<std::string> fields = split_csv_line(line);
        MarketInterval interval;
        if (!parse_interval_row(fields, interval)) {
            return {false, "failed to parse interval row", {}};
        }
        intervals.push_back(interval);
    }

    return {true, "ok", intervals};
}

}  // namespace eode
