# Architecture

## Purpose

This project models a small, deterministic energy-operations decision engine that combines:
- battery telemetry,
- market or interval operating data,
- validation rules,
- safety checks,
- dispatch decisions.

It is intentionally small enough to review quickly while still reflecting the structure of a real engineering software component.

## Core Flow

1. External systems provide telemetry and interval inputs.
2. `DataValidator` checks the input ranges and required fields.
3. `DispatchPolicy` evaluates the requested operating mode against the current conditions.
4. `EmsController` applies policy and emits a final dispatch command.

## Main Components

### Domain types

Defined in `include/eode/types.hpp`.

These types represent:
- `BatteryTelemetry`
- `MarketInterval`
- `SystemInputs`
- `DispatchCommand`

The intent is to keep the domain model plain and testable.

### DataValidator

Defined in `include/eode/validator.hpp` and implemented in `src/validator.cpp`.

Responsibilities:
- validate telemetry ranges,
- validate interval data consistency,
- return clear failure reasons.

This stands in for the kind of engineering data checks a production system would perform before dispatch logic runs.

### DispatchPolicy

Defined in `include/eode/controller.hpp` and implemented in `src/controller.cpp`.

Responsibilities:
- evaluate the requested operating mode,
- compute a requested power setpoint,
- keep decisions deterministic for the same inputs.

### EmsController

Defined in `include/eode/controller.hpp` and implemented in `src/controller.cpp`.

Responsibilities:
- validate the input,
- apply policy,
- produce a final `DispatchCommand`.

## Current Modes

- `SelfConsumption`
- `PeakShaving`
- `ReserveHold`
- `MarketConstrainedDispatch`

These are intentionally simplified, but they show how mode-dependent logic is separated from input validation.

## Boundaries

This project does not currently include:
- database integration,
- SCADA integration,
- real-time scheduling,
- external market feeds,
- hardware interfaces.

Those should remain outside the core control library and be connected later through adapters.
