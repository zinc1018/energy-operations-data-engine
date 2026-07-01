#include "eode/controller.hpp"

#include <algorithm>

namespace eode {

namespace {

double clamp_non_negative(double value) {
    return std::max(0.0, value);
}

}  // namespace

DispatchCommand DispatchPolicy::evaluate(const SystemInputs& inputs) const {
    if (!inputs.grid_available) {
        return {DispatchAction::Idle, 0.0, "grid unavailable"};
    }

    if (inputs.battery.temperature_c > 45.0) {
        return {DispatchAction::Idle, 0.0, "temperature protection active"};
    }

    if (inputs.battery.state_of_charge_pct <= inputs.reserve_target_soc_pct &&
        inputs.mode != OperatingMode::SelfConsumption) {
        return {DispatchAction::Idle, 0.0, "reserve protection active"};
    }

    const double solar_surplus_kw =
        inputs.interval.local_generation_kw - inputs.interval.site_demand_kw;
    const double demand_gap_kw =
        inputs.interval.site_demand_kw - inputs.interval.local_generation_kw;

    switch (inputs.mode) {
        case OperatingMode::SelfConsumption:
            if (solar_surplus_kw > 0.0 && inputs.battery.state_of_charge_pct < 95.0) {
                return {
                    DispatchAction::Charge,
                    std::min(solar_surplus_kw, inputs.interval.import_limit_kw),
                    "charge from local surplus",
                };
            }
            if (demand_gap_kw > 0.0 && inputs.battery.state_of_charge_pct > inputs.reserve_target_soc_pct) {
                return {
                    DispatchAction::Discharge,
                    std::min(demand_gap_kw, inputs.interval.export_limit_kw),
                    "discharge to reduce site import",
                };
            }
            return {DispatchAction::Idle, 0.0, "balanced self-consumption state"};

        case OperatingMode::PeakShaving:
            if (demand_gap_kw > 50.0 && inputs.battery.state_of_charge_pct > inputs.reserve_target_soc_pct) {
                return {
                    DispatchAction::Discharge,
                    std::min(demand_gap_kw - 50.0, inputs.interval.export_limit_kw),
                    "peak shaving dispatch",
                };
            }
            return {DispatchAction::Idle, 0.0, "peak below shave threshold"};

        case OperatingMode::ReserveHold:
            return {DispatchAction::Idle, 0.0, "holding reserve capacity"};

        case OperatingMode::MarketConstrainedDispatch:
            if (inputs.interval.market_price_per_mwh >= 100.0 &&
                demand_gap_kw > 0.0 &&
                inputs.battery.state_of_charge_pct > inputs.reserve_target_soc_pct) {
                return {
                    DispatchAction::Discharge,
                    std::min(clamp_non_negative(demand_gap_kw), inputs.interval.export_limit_kw),
                    "market-constrained discharge",
                };
            }
            if (solar_surplus_kw > 0.0 && inputs.battery.state_of_charge_pct < 90.0) {
                return {
                    DispatchAction::Charge,
                    std::min(clamp_non_negative(solar_surplus_kw), inputs.interval.import_limit_kw),
                    "charge during low-cost or surplus interval",
                };
            }
            return {DispatchAction::Idle, 0.0, "market conditions do not justify action"};
    }

    return {DispatchAction::Invalid, 0.0, "unsupported operating mode"};
}

DispatchCommand EmsController::evaluate(const SystemInputs& inputs) const {
    const ValidationResult result = validator_.validate(inputs);
    if (!result.ok) {
        return {DispatchAction::Invalid, 0.0, result.reason};
    }

    return policy_.evaluate(inputs);
}

}  // namespace eode
