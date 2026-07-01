# Grid Operations Scenario

## Scenario

This project models a small behind-the-meter battery system operating with interval-based grid and market data.

The site has:
- a battery connected through an inverter,
- site demand that changes each interval,
- optional local generation such as solar,
- import and export limits,
- an optional price signal that can influence dispatch.

## Decision Objective

For each interval, the controller decides whether to:
- charge,
- discharge,
- hold reserve,
- idle.

The decision must respect:
- battery state of charge,
- temperature constraints,
- reserve target,
- grid availability,
- import and export limits.

## Why This Scenario Matters

This scenario is a good fit for utility and power-software roles because it combines:
- power-system operating constraints,
- structured engineering data,
- deterministic decision logic,
- interval-based control behavior.

It is also close to the kind of software reasoning needed for:
- electricity market operations,
- grid automation support,
- real-time or near-real-time decision support.

## Sample Interval Flow

1. Load a market interval record.
2. Validate the record and its numeric ranges.
3. Combine the interval record with current battery telemetry.
4. Run the selected operating mode.
5. Emit a dispatch command and explanation.

## Example Use Cases

### Market-constrained discharge

When:
- market price is high,
- site demand exceeds local generation,
- the battery is above reserve target,

Then:
- discharge may be selected to reduce import or support higher-value operation.

### Self-consumption charge

When:
- local generation exceeds site demand,
- battery state of charge is below the upper bound,

Then:
- charge may be selected to absorb surplus local generation.

### Reserve hold

When:
- state of charge is near the reserve threshold,

Then:
- discharge is blocked and the system holds reserve.

## Limits Of This Version

This scenario is intentionally simplified:
- one interval record at a time,
- no market bid stack,
- no external data store,
- no asynchronous feeds,
- no production scheduling engine.

That is acceptable for this project stage because the goal is to demonstrate sound engineering structure first.
