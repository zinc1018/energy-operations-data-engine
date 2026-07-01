#pragma once

#include <string>

namespace eode {

enum class OperatingMode {
    SelfConsumption,
    PeakShaving,
    ReserveHold,
    MarketConstrainedDispatch,
};

enum class DispatchAction {
    Charge,
    Discharge,
    Idle,
    Invalid,
};

struct BatteryTelemetry {
    double voltage_v = 0.0;
    double current_a = 0.0;
    double temperature_c = 0.0;
    double state_of_charge_pct = 0.0;
};

struct MarketInterval {
    long long timestamp_epoch_s = 0;
    double site_demand_kw = 0.0;
    double local_generation_kw = 0.0;
    double market_price_per_mwh = 0.0;
    double import_limit_kw = 0.0;
    double export_limit_kw = 0.0;
};

struct SystemInputs {
    BatteryTelemetry battery;
    MarketInterval interval;
    bool grid_available = true;
    OperatingMode mode = OperatingMode::SelfConsumption;
    double reserve_target_soc_pct = 20.0;
};

struct DispatchCommand {
    DispatchAction action = DispatchAction::Idle;
    double target_power_kw = 0.0;
    std::string reason;
};

struct ValidationResult {
    bool ok = false;
    std::string reason;
};

}  // namespace eode
