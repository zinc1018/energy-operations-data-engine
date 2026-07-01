#include "eode/validator.hpp"

namespace eode {

ValidationResult DataValidator::validate(const SystemInputs& inputs) const {
    if (inputs.battery.state_of_charge_pct < 0.0 ||
        inputs.battery.state_of_charge_pct > 100.0) {
        return {false, "state of charge out of range"};
    }

    if (inputs.battery.temperature_c < -40.0 ||
        inputs.battery.temperature_c > 85.0) {
        return {false, "battery temperature out of range"};
    }

    if (inputs.interval.timestamp_epoch_s <= 0) {
        return {false, "interval timestamp must be positive"};
    }

    if (inputs.interval.site_demand_kw < 0.0 ||
        inputs.interval.local_generation_kw < 0.0) {
        return {false, "demand and generation must be non-negative"};
    }

    if (inputs.interval.import_limit_kw < 0.0 ||
        inputs.interval.export_limit_kw < 0.0) {
        return {false, "import and export limits must be non-negative"};
    }

    if (inputs.reserve_target_soc_pct < 0.0 ||
        inputs.reserve_target_soc_pct > 100.0) {
        return {false, "reserve target state of charge out of range"};
    }

    return {true, "ok"};
}

}  // namespace eode
