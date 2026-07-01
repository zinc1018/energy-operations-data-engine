#include "eode/controller.hpp"
#include "eode/market_io.hpp"

#include <iostream>
#include <string>

namespace {

std::string action_name(eode::DispatchAction action) {
    switch (action) {
        case eode::DispatchAction::Charge:
            return "charge";
        case eode::DispatchAction::Discharge:
            return "discharge";
        case eode::DispatchAction::Idle:
            return "idle";
        case eode::DispatchAction::Invalid:
            return "invalid";
    }

    return "unknown";
}

}  // namespace

int main(int argc, char** argv) {
    const std::string path =
        argc > 1 ? argv[1] : "data/sample_market_intervals.csv";

    eode::MarketIntervalCsvReader reader;
    const eode::MarketReadResult result = reader.read_file(path);
    if (!result.ok) {
        std::cerr << "failed to read interval data: " << result.reason << '\n';
        return 1;
    }

    eode::EmsController controller;

    for (const eode::MarketInterval& interval : result.intervals) {
        eode::SystemInputs inputs;
        inputs.battery.voltage_v = 750.0;
        inputs.battery.current_a = 20.0;
        inputs.battery.temperature_c = 25.0;
        inputs.battery.state_of_charge_pct = 65.0;
        inputs.interval = interval;
        inputs.grid_available = true;
        inputs.mode = eode::OperatingMode::MarketConstrainedDispatch;
        inputs.reserve_target_soc_pct = 20.0;

        const eode::DispatchCommand command = controller.evaluate(inputs);
        std::cout
            << "interval=" << interval.timestamp_epoch_s
            << " action=" << action_name(command.action)
            << " power_kw=" << command.target_power_kw
            << " reason=\"" << command.reason << "\"\n";
    }

    return 0;
}
