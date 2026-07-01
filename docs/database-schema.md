# Database Schema

## Purpose

This document shows how the current domain model maps into a relational schema suitable for interval-oriented energy operations data.

The intent is not to implement a full persistence layer yet. The intent is to show that the C++ model has been designed with structured storage and traceable decision records in mind.

## Tables

### `battery_telemetry`

Stores battery state snapshots.

Columns:
- `id` INTEGER PRIMARY KEY
- `timestamp_epoch_s` INTEGER NOT NULL
- `voltage_v` REAL NOT NULL
- `current_a` REAL NOT NULL
- `temperature_c` REAL NOT NULL
- `state_of_charge_pct` REAL NOT NULL

### `market_intervals`

Stores interval-level operating inputs.

Columns:
- `id` INTEGER PRIMARY KEY
- `timestamp_epoch_s` INTEGER NOT NULL UNIQUE
- `site_demand_kw` REAL NOT NULL
- `local_generation_kw` REAL NOT NULL
- `market_price_per_mwh` REAL NOT NULL
- `import_limit_kw` REAL NOT NULL
- `export_limit_kw` REAL NOT NULL

### `dispatch_decisions`

Stores controller outputs for auditability and replay.

Columns:
- `id` INTEGER PRIMARY KEY
- `timestamp_epoch_s` INTEGER NOT NULL
- `operating_mode` TEXT NOT NULL
- `dispatch_action` TEXT NOT NULL
- `target_power_kw` REAL NOT NULL
- `reason` TEXT NOT NULL

## Why These Tables

This schema supports the core engineering story:
- telemetry can be stored independently,
- interval data is traceable by timestamp,
- decisions can be reconstructed and audited later.

That is a sensible fit for software supporting electricity-market or grid-operations workflows.

## Evolution Path

Possible later additions:
- foreign-key linkage between telemetry and decisions,
- scenario IDs for replay batches,
- quality flags for input validation,
- source-system metadata,
- operator overrides and acknowledgement state.
