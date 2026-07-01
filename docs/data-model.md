# Data Model

## Design Goal

The data model is deliberately small and explicit. It is intended to show how engineering and market-related data can be represented in a way that is:
- readable,
- testable,
- deterministic,
- easy to connect to a relational schema later.

## Entities

### BatteryTelemetry

Represents the current battery state:
- `voltage_v`
- `current_a`
- `temperature_c`
- `state_of_charge_pct`

### MarketInterval

Represents interval-based operating inputs:
- `timestamp_epoch_s`
- `site_demand_kw`
- `local_generation_kw`
- `market_price_per_mwh`
- `import_limit_kw`
- `export_limit_kw`

This can be viewed as the core engineering record for a dispatch decision.

### OperatingMode

Enumerates the requested behavior:
- `SelfConsumption`
- `PeakShaving`
- `ReserveHold`
- `MarketConstrainedDispatch`

### SystemInputs

Combines:
- battery telemetry,
- interval data,
- grid availability,
- requested operating mode,
- reserve target.

This is the main input object passed into the controller.

### DispatchCommand

Represents the controller output:
- `action`
- `target_power_kw`
- `reason`

## Relational Mapping Direction

If later connected to a relational database, the natural mapping would be:

- `battery_telemetry`
  - timestamp
  - voltage
  - current
  - temperature
  - state_of_charge
- `market_intervals`
  - interval timestamp
  - demand
  - generation
  - price
  - import limit
  - export limit
- `dispatch_decisions`
  - decision timestamp
  - mode
  - action
  - target power
  - reason

This keeps the current C++ types aligned with a realistic future data-management path without adding unnecessary infrastructure now.
