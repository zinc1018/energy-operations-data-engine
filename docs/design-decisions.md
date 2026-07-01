# Design Decisions

## Purpose

This note explains the main engineering choices in the current project structure.

The goal is not to maximize features. The goal is to make the design easy to review, easy to test, and easy to extend toward a more realistic grid or electricity-market application.

## 1. Deterministic Core First

The controller is deliberately deterministic:
- same validated input,
- same dispatch result,
- same explanation string.

Why:
- deterministic behavior is easier to test,
- easier to reason about in safety-sensitive domains,
- easier to validate when moving toward operational or market workflows.

## 2. Validation Separate From Dispatch

`DataValidator` is separate from `DispatchPolicy`.

Why:
- invalid engineering data should be rejected before policy logic runs,
- validation rules change for different data sources,
- separating validation keeps the dispatch logic easier to read.

This mirrors real systems where ingestion quality and control behavior are related but distinct concerns.

## 3. Plain Domain Types

The project uses simple structs for:
- telemetry,
- interval data,
- system inputs,
- dispatch outputs.

Why:
- plain types are easy to inspect,
- they map naturally to relational records later,
- they keep the code close to the engineering concepts.

This is more useful here than introducing heavy abstractions too early.

## 4. Interval Data Before Full Data Infrastructure

The project currently reads CSV interval data instead of connecting to a real database or live feed.

Why:
- it demonstrates the data model without infrastructure overhead,
- it keeps the project portable and reviewable,
- it still shows how external operational data can drive decisions.

This is enough to prove the design direction before adding storage or integration complexity.

## 5. Battery As A Scenario Inside A Broader Energy Project

The project is not named only around batteries, even though battery EMS is an important scenario.

Why:
- the target role is broader than battery control,
- the stronger story is energy operations and engineering data,
- battery logic fits better as one operational use case inside that wider frame.

## 6. Small CLI Instead Of Bigger Application Shell

The repo includes a small CLI that reads interval data and prints decisions.

Why:
- it gives a reviewer something concrete to run,
- it proves the code is not just library scaffolding,
- it avoids pulling in UI or service-framework complexity too early.

## 7. Test Edge Cases Early

The tests cover:
- invalid interval data,
- reserve protection,
- grid unavailable behavior,
- deterministic replay,
- dispatch from sample CSV data.

Why:
- these edge cases communicate engineering maturity better than adding many nominal-path features,
- they demonstrate operational correctness,
- they reinforce the data-management angle of the target role.

## 8. What Is Intentionally Deferred

The following are intentionally not implemented yet:
- relational database integration,
- multi-interval optimization,
- market bid logic,
- SCADA or external control integration,
- state estimation models,
- production logging and configuration layers.

Why:
- each of these is valuable,
- but adding them now would increase surface area faster than it increases portfolio clarity.

## 9. Intended Evolution Path

The current design is meant to evolve in this order:

1. Keep the domain model stable.
2. Expand input handling.
3. Add stronger interval and market scenarios.
4. Add database-backed adapters.
5. Add more production-like operational boundaries.

That sequence keeps the project understandable while still showing a credible growth path.
