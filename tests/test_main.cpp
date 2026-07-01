#include "eode/controller.hpp"
#include "eode/market_io.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

std::string sample_csv_path() {
#ifdef EODE_SOURCE_DIR
    return std::string(EODE_SOURCE_DIR) + "/data/sample_market_intervals.csv";
#else
    return "data/sample_market_intervals.csv";
#endif
}

std::string invalid_csv_path() {
#ifdef EODE_SOURCE_DIR
    return std::string(EODE_SOURCE_DIR) + "/data/invalid_market_intervals.csv";
#else
    return "data/invalid_market_intervals.csv";
#endif
}

std::string reserve_csv_path() {
#ifdef EODE_SOURCE_DIR
    return std::string(EODE_SOURCE_DIR) + "/data/reserve_hold_interval.csv";
#else
    return "data/reserve_hold_interval.csv";
#endif
}

std::string grid_unavailable_csv_path() {
#ifdef EODE_SOURCE_DIR
    return std::string(EODE_SOURCE_DIR) + "/data/grid_unavailable_interval.csv";
#else
    return "data/grid_unavailable_interval.csv";
#endif
}

void require(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "test failure: " << message << '\n';
        std::exit(1);
    }
}

eode::SystemInputs base_inputs() {
    eode::SystemInputs inputs;
    inputs.battery.voltage_v = 750.0;
    inputs.battery.current_a = 20.0;
    inputs.battery.temperature_c = 25.0;
    inputs.battery.state_of_charge_pct = 65.0;
    inputs.interval.timestamp_epoch_s = 1751385600;
    inputs.interval.site_demand_kw = 120.0;
    inputs.interval.local_generation_kw = 40.0;
    inputs.interval.market_price_per_mwh = 120.0;
    inputs.interval.import_limit_kw = 100.0;
    inputs.interval.export_limit_kw = 80.0;
    inputs.grid_available = true;
    inputs.mode = eode::OperatingMode::MarketConstrainedDispatch;
    inputs.reserve_target_soc_pct = 20.0;
    return inputs;
}

void test_invalid_interval_rejected() {
    eode::SystemInputs inputs = base_inputs();
    inputs.interval.timestamp_epoch_s = 0;

    eode::EmsController controller;
    const eode::DispatchCommand command = controller.evaluate(inputs);

    require(command.action == eode::DispatchAction::Invalid,
            "invalid interval should be rejected");
}

void test_market_dispatch_discharges() {
    eode::SystemInputs inputs = base_inputs();

    eode::EmsController controller;
    const eode::DispatchCommand command = controller.evaluate(inputs);

    require(command.action == eode::DispatchAction::Discharge,
            "market-constrained mode should discharge at high price");
    require(command.target_power_kw > 0.0,
            "discharge command should request positive power");
}

void test_reserve_blocks_discharge() {
    eode::SystemInputs inputs = base_inputs();
    inputs.battery.state_of_charge_pct = 18.0;

    eode::EmsController controller;
    const eode::DispatchCommand command = controller.evaluate(inputs);

    require(command.action == eode::DispatchAction::Idle,
            "reserve protection should block discharge");
}

void test_decisions_are_deterministic() {
    eode::SystemInputs inputs = base_inputs();

    eode::EmsController controller;
    const eode::DispatchCommand first = controller.evaluate(inputs);
    const eode::DispatchCommand second = controller.evaluate(inputs);

    require(first.action == second.action, "actions should be deterministic");
    require(first.target_power_kw == second.target_power_kw,
            "power targets should be deterministic");
    require(first.reason == second.reason, "reasons should be deterministic");
}

void test_csv_reader_loads_intervals() {
    eode::MarketIntervalCsvReader reader;
    const eode::MarketReadResult result = reader.read_file(sample_csv_path());

    require(result.ok, "csv reader should load sample data");
    require(result.intervals.size() == 3, "csv reader should load three intervals");
    require(result.intervals[0].market_price_per_mwh == 120.0,
            "first interval price should match sample data");
}

void test_csv_interval_can_drive_dispatch() {
    eode::MarketIntervalCsvReader reader;
    const eode::MarketReadResult result = reader.read_file(sample_csv_path());

    require(result.ok, "csv reader should succeed before controller test");

    eode::SystemInputs inputs = base_inputs();
    inputs.interval = result.intervals[2];

    eode::EmsController controller;
    const eode::DispatchCommand command = controller.evaluate(inputs);

    require(command.action == eode::DispatchAction::Discharge,
            "high-price interval from csv should produce discharge");
}

void test_invalid_csv_interval_leads_to_invalid_command() {
    eode::MarketIntervalCsvReader reader;
    const eode::MarketReadResult result = reader.read_file(invalid_csv_path());

    require(result.ok, "invalid sample row should still parse structurally");
    require(result.intervals.size() == 1, "invalid dataset should contain one interval");

    eode::SystemInputs inputs = base_inputs();
    inputs.interval = result.intervals[0];

    eode::EmsController controller;
    const eode::DispatchCommand command = controller.evaluate(inputs);

    require(command.action == eode::DispatchAction::Invalid,
            "validator should reject zero timestamp interval");
}

void test_reserve_dataset_blocks_discharge() {
    eode::MarketIntervalCsvReader reader;
    const eode::MarketReadResult result = reader.read_file(reserve_csv_path());

    require(result.ok, "reserve dataset should load");

    eode::SystemInputs inputs = base_inputs();
    inputs.battery.state_of_charge_pct = 15.0;
    inputs.interval = result.intervals[0];

    eode::EmsController controller;
    const eode::DispatchCommand command = controller.evaluate(inputs);

    require(command.action == eode::DispatchAction::Idle,
            "reserve dataset should hold dispatch when state of charge is low");
}

void test_grid_unavailable_forces_idle() {
    eode::MarketIntervalCsvReader reader;
    const eode::MarketReadResult result = reader.read_file(grid_unavailable_csv_path());

    require(result.ok, "grid-unavailable dataset should load");

    eode::SystemInputs inputs = base_inputs();
    inputs.interval = result.intervals[0];
    inputs.grid_available = false;

    eode::EmsController controller;
    const eode::DispatchCommand command = controller.evaluate(inputs);

    require(command.action == eode::DispatchAction::Idle,
            "grid unavailable should force idle");
    require(command.reason == "grid unavailable",
            "grid unavailable reason should be explicit");
}

}  // namespace

int main() {
    test_invalid_interval_rejected();
    test_market_dispatch_discharges();
    test_reserve_blocks_discharge();
    test_decisions_are_deterministic();
    test_csv_reader_loads_intervals();
    test_csv_interval_can_drive_dispatch();
    test_invalid_csv_interval_leads_to_invalid_command();
    test_reserve_dataset_blocks_discharge();
    test_grid_unavailable_forces_idle();

    std::cout << "all tests passed\n";
    return 0;
}
