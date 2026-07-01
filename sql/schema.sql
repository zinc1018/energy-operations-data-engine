CREATE TABLE IF NOT EXISTS battery_telemetry (
    id INTEGER PRIMARY KEY,
    timestamp_epoch_s INTEGER NOT NULL,
    voltage_v REAL NOT NULL,
    current_a REAL NOT NULL,
    temperature_c REAL NOT NULL,
    state_of_charge_pct REAL NOT NULL
);

CREATE TABLE IF NOT EXISTS market_intervals (
    id INTEGER PRIMARY KEY,
    timestamp_epoch_s INTEGER NOT NULL UNIQUE,
    site_demand_kw REAL NOT NULL,
    local_generation_kw REAL NOT NULL,
    market_price_per_mwh REAL NOT NULL,
    import_limit_kw REAL NOT NULL,
    export_limit_kw REAL NOT NULL
);

CREATE TABLE IF NOT EXISTS dispatch_decisions (
    id INTEGER PRIMARY KEY,
    timestamp_epoch_s INTEGER NOT NULL,
    operating_mode TEXT NOT NULL,
    dispatch_action TEXT NOT NULL,
    target_power_kw REAL NOT NULL,
    reason TEXT NOT NULL
);
