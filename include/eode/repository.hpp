#pragma once

#include "eode/types.hpp"

#include <string>
#include <vector>

namespace eode {

class MarketIntervalRepository {
public:
    virtual ~MarketIntervalRepository() = default;

    virtual std::vector<MarketInterval> load_intervals() const = 0;
};

class DispatchDecisionRepository {
public:
    virtual ~DispatchDecisionRepository() = default;

    virtual void save_decision(
        long long timestamp_epoch_s,
        OperatingMode mode,
        const DispatchCommand& command) = 0;
};

class SqliteMarketIntervalRepository : public MarketIntervalRepository {
public:
    explicit SqliteMarketIntervalRepository(std::string database_path);

    std::vector<MarketInterval> load_intervals() const override;
    const std::string& database_path() const;

private:
    std::string database_path_;
};

class SqliteDispatchDecisionRepository : public DispatchDecisionRepository {
public:
    explicit SqliteDispatchDecisionRepository(std::string database_path);

    void save_decision(
        long long timestamp_epoch_s,
        OperatingMode mode,
        const DispatchCommand& command) override;

    const std::string& database_path() const;

private:
    std::string database_path_;
};

}  // namespace eode
