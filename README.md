# Energy Operations Data Engine

C++ project for utility, grid software, and energy data engineering roles.

## Purpose

- Demonstrate engineering judgment across battery control, grid data, and power-system software.
- Align the project with roles that sit at the intersection of energy systems, software, and data management.
- Provide a credible GitHub artifact for utility and industrial power employers, including Hitachi Energy.

## What It Models

This project models a small deterministic engine that combines:
- battery telemetry,
- interval-based operating data,
- validation rules,
- safety checks,
- dispatch decisions.

The current scenario is a behind-the-meter storage system that reacts to:
- site demand,
- local generation,
- import and export limits,
- optional market price signals,
- reserve and protection constraints.

## Why It Fits The Target Role

Target role direction:
- battery EMS logic,
- electricity market and power-system data handling,
- deterministic control and constraint evaluation,
- Linux/database-aware engineering design.

This is aimed at roles like Hitachi Energy's `Senior Data Management Engineer - Electricity Market`, where the useful overlap is:
- power-system reasoning,
- engineering data modeling,
- software structure in C++,
- validation and deterministic decision support.

## Repository Layout

- `include/eode/`
  Core domain types and interfaces.
- `src/`
  Controller, validation, and CSV interval reader implementations.
- `app/main.cpp`
  Small CLI that reads interval data and prints dispatch decisions.
- `tests/test_main.cpp`
  Validation, dispatch, determinism, and CSV reader tests.
- `data/sample_market_intervals.csv`
  Sample interval dataset for the CLI and tests.
- `sql/schema.sql`
  Relational schema draft for interval, telemetry, and dispatch decision data.
- `docs/`
  Architecture, data model, scenario, and role-fit notes.

## Build With Local CMake

```sh
/Users/rgezmtb/Documents/Projects/tools/cmake-4.3.4-macos-universal/CMake.app/Contents/bin/cmake \
  -S . \
  -B build-cmake

/Users/rgezmtb/Documents/Projects/tools/cmake-4.3.4-macos-universal/CMake.app/Contents/bin/cmake \
  --build build-cmake
```

## Run Tests

```sh
./build-cmake/energy_operations_tests
```

Expected result:

```text
all tests passed
```

## Run The CLI

```sh
./build-cmake/energy_operations_cli data/sample_market_intervals.csv
```

Example output:

```text
interval=1751385600 action=discharge power_kw=80 reason="market-constrained discharge"
interval=1751386500 action=charge power_kw=25 reason="charge during low-cost or surplus interval"
interval=1751387400 action=discharge power_kw=80 reason="market-constrained discharge"
```

## Current Scope

Implemented now:
- interval CSV loading,
- input validation,
- deterministic dispatch logic,
- battery reserve protection,
- market-constrained dispatch behavior,
- repository interfaces for future database-backed adapters,
- staged relational schema for structured storage,
- executable tests and CLI output.

Not implemented yet:
- relational database integration,
- production market feeds,
- SCADA integration,
- scheduling across many intervals,
- battery state estimation beyond simple thresholds.

## Key Supporting Docs

- `PLAN.md`
- `docs/architecture.md`
- `docs/data-model.md`
- `docs/database-schema.md`
- `docs/design-decisions.md`
- `docs/grid-operations-scenario.md`
- `docs/hitachi-fit.md`

## Repository Hygiene

- `.gitignore` excludes local build artifacts and editor files.
- `LICENSE` uses the MIT license for straightforward GitHub publishing.
