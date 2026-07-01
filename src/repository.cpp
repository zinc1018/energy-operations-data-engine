#include "eode/repository.hpp"

#include <stdexcept>

namespace eode {

SqliteMarketIntervalRepository::SqliteMarketIntervalRepository(std::string database_path)
    : database_path_(std::move(database_path)) {}

std::vector<MarketInterval> SqliteMarketIntervalRepository::load_intervals() const {
    throw std::runtime_error(
        "SQLite integration is not implemented yet; use CSV input for now");
}

const std::string& SqliteMarketIntervalRepository::database_path() const {
    return database_path_;
}

SqliteDispatchDecisionRepository::SqliteDispatchDecisionRepository(std::string database_path)
    : database_path_(std::move(database_path)) {}

void SqliteDispatchDecisionRepository::save_decision(
    long long,
    OperatingMode,
    const DispatchCommand&) {
    throw std::runtime_error(
        "SQLite integration is not implemented yet; schema and interfaces are staged first");
}

const std::string& SqliteDispatchDecisionRepository::database_path() const {
    return database_path_;
}

}  // namespace eode
