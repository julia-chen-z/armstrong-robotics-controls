# Armstrong Robotics Controls

Controls and telemetry components for Armstrong industrial robot cells. The
repository covers the signals engineers use to investigate cycle execution,
gripper behavior, safety interlocks, power health, and robot state across UR,
KUKA, Yu-Cobot, CNC, and Isaac Sim systems.

The telemetry model follows FactoryNet's Setpoint-Effort-Feedback-Context
(S-E-F-C) taxonomy. Commanded intent remains separate from actuation effort,
measured response, and operating context so faults can be compared across
different machines.

## Repository layout

- `src/robot_state_bridge.cpp` publishes named joint and controller telemetry.
- `src/gripper_controller.cpp` handles width, force, command, and grip state.
- `src/safety_plc_bridge.cpp` maps PLC interlocks and safety modes.
- `src/power_monitor.cpp` publishes controller and fieldbus power state.
- `src/cycle_state_machine.cpp` tracks approach, grip, transfer, place, and recovery.
- `config/cell_manifest.yaml` identifies deployed cells and firmware versions.
- `docs/telemetry_contract.md` maps firmware signals to recorded data topics.

## Signal flow

```text
setpoint + controller + gripper + safety PLC
                  |
                  v
       effort and fieldbus bridges
                  |
                  v
       feedback + operating context
                  |
                  v
       MCAP mission recording
```

## Primary channels

- `/robot/joints/state`
- `/robot/joints/setpoint`
- `/robot/joints/effort`
- `/robot/controller/state`
- `/gripper/state`
- `/gripper/command`
- `/plc/interlocks`
- `/safety/state`
- `/power/state`
- `/cycle/state`

The telemetry contract is intentionally explicit: values needed for fleet-wide
analysis should be materialized as typed fields rather than opaque payloads.

## Dataset basis

The demo recordings are based on the
[FactoryNet dataset](https://github.com/Forgis-Labs/FactoryNet), which includes
real UR3, KUKA KR10, Yu-Cobot, UR3e, and CNC episodes alongside Isaac Sim UR5
episodes. FactoryNet covers pick-and-place, screwdriving, peg-in-hole, and
machining tasks with healthy and labelled fault executions.
