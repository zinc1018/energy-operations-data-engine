# Energy Operations Data Engine Plan

## Goal

Create a standalone GitHub project centered on battery energy management plus electricity-market and grid data handling. The project should feel credible to an engineering reviewer and demonstrate structured thinking about controls, data, software design, and power-system constraints.

## Positioning

This is a career-focused engineering project, not a full production grid platform. The aim is to show:
- domain understanding,
- system decomposition,
- practical software design,
- testable control and data logic,
- concise technical documentation.

Primary target role:
- senior energy software or data-management engineering role with electricity-market and grid focus

That role emphasizes:
- electricity market operations,
- power system analysis,
- real-time control,
- data management solutions,
- software lifecycle work,
- Python, C/C++, or FORTRAN,
- relational databases,
- Linux.

## Priority Sequence

Build order for this portfolio thread:
1. Energy and grid data first.
2. Battery EMS as a scenario inside the broader energy-operations project.
3. Revisit whether a battery-specific repo is needed only after the energy project is solid.

This keeps the project aligned with broader energy data-management and engineering software roles instead of narrowing too early.

## Concept

A battery EMS is the higher-level layer that decides how a battery should be used within a larger system. It monitors state, protects against unsafe operation, and coordinates charging and discharging behavior with external systems.

For this project, the EMS is only part of the story. The project should also demonstrate how engineering data is modeled and processed for grid-related decisions, especially when load, generation, market signals, and operating constraints interact.

Useful distinction:
- `BMS` focuses on pack and cell safety, balancing, and low-level protection.
- `EMS` focuses on higher-level energy flow, dispatch decisions, charge strategy, and system coordination.

## Showcase Scenario

Use a stationary battery storage and grid-operations scenario as the default reference case:
- battery connected to an inverter,
- market interval data,
- optional solar input,
- site load demand,
- optional grid import/export policy,
- dispatch constraints driven by market or operating conditions.

This scenario is easier to explain than an EV stack and still demonstrates real EMS and grid decision-making.

## Core Functions To Demonstrate

- Monitor voltage, current, temperature, and state of charge.
- Enforce operating limits for charge, discharge, and temperature.
- Decide whether to charge, discharge, or idle based on system conditions.
- Represent market-relevant or grid-relevant operating inputs such as interval demand, generation, and optional price signals.
- Organize engineering data in a way that can be stored, validated, and tested.
- Represent basic operating modes such as peak shaving, self-consumption, and reserve protection.
- Expose clear interfaces between measurements, policy, and dispatch logic.

## Proposed Repository Scope

### Documentation

- `README.md`
  - project summary,
  - why it matters,
  - architecture overview,
  - build and test instructions.
- `PLAN.md`
  - this project plan and scope.
- `docs/architecture.md`
  - major components,
  - data flow,
  - assumptions,
  - boundaries between EMS and BMS.
- `docs/data-model.md`
  - engineering entities,
  - market interval data,
  - telemetry structures,
  - database-oriented thinking.

### Code

- `src/`
  - EMS controller logic,
  - market and telemetry data handling,
  - operating mode evaluation,
  - safety gate checks,
  - lightweight domain models for telemetry and commands.
- `include/`
  - public headers and interfaces.
- `tests/`
  - controller behavior tests,
  - data validation tests,
  - safety threshold tests,
  - scenario-based dispatch tests.

## Suggested Technical Shape

Language:
- C++ for the core logic, aligned with the original request.

Recommended design:
- keep the controller deterministic,
- separate policy from measurement parsing,
- separate data ingestion/modeling from dispatch decisions,
- use plain structs for telemetry and command outputs,
- use simple repository or adapter boundaries for relational data integration,
- keep dependencies minimal so the repo is easy to build and review.

## Minimal Architecture

The first useful version should include these logical parts:

- `BatteryTelemetry`
  - voltage,
  - current,
  - temperature,
  - state of charge.
- `MarketInterval`
  - timestamp,
  - site demand,
  - local generation,
  - optional market price,
  - import/export limits.
- `SystemInputs`
  - load demand or interval demand,
  - solar generation or local generation,
  - grid availability,
  - mode selection.
- `DataValidator`
  - checks required fields, ranges, and consistency of engineering input data.
- `SafetyEvaluator`
  - rejects unsafe charge/discharge requests.
- `DispatchPolicy`
  - decides desired power direction and magnitude.
- `EmsController`
  - combines safety and policy into a final command.

## Example Modes

- `SelfConsumption`
  - use solar first, then battery where allowed.
- `PeakShaving`
  - discharge battery to reduce site peak demand.
- `ReserveHold`
  - preserve minimum state of charge for backup availability.
- `MarketConstrainedDispatch`
  - allow dispatch decisions to respect interval constraints and optional price or operating thresholds.

## Test Strategy

The project should prove behavior with small, readable tests such as:

- do not charge when temperature is above limit,
- do not discharge below reserve state of charge,
- charge when solar surplus exists and the battery can accept power,
- discharge during peak load when policy allows,
- idle when grid is unavailable and battery conditions do not permit action,
- reject malformed or incomplete market interval data,
- preserve deterministic decisions when the same validated inputs are replayed.

## Non-Goals

- detailed electrochemical cell modeling,
- production market integration,
- real hardware drivers,
- SCADA integration,
- real-time scheduling framework,
- production-grade state estimation.

These can be mentioned as future work without expanding project scope too early.

## Milestones

1. Finalize repo structure and documentation baseline.
2. Add architecture document and interfaces.
3. Implement a small C++ EMS controller with 2-3 operating modes.
4. Add data models for interval and telemetry inputs.
5. Add tests covering safety, validation, and dispatch behavior.
6. Polish the README so the project is easy to evaluate on GitHub.

## Immediate Next Build Step

Create the initial scaffold:
- `docs/architecture.md`
- `docs/data-model.md`
- `include/`
- `src/`
- `tests/`

Then implement a minimal controller around a stationary battery storage and grid-interval use case.
