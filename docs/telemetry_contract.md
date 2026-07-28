# Telemetry Contract

Armstrong recordings preserve source-native rates and schemas where practical.
Operational values required for analysis are recorded as typed fields. Signals
are also classified using FactoryNet's S-E-F-C vocabulary:

- **Setpoint:** commanded joint, TCP, gripper, and tool targets.
- **Effort:** current, torque, voltage, power, and contact force.
- **Feedback:** measured joint, TCP, gripper, and object state.
- **Context:** task phase, payload, temperature, safety mode, and fault labels.

| Topic | Required fields | Typical rate |
|---|---|---:|
| `/robot/joints/setpoint` | joint, position_rad, velocity_rad_s, acceleration_rad_s2 | 100 Hz |
| `/robot/joints/effort` | joint, torque_nm, current_a, voltage_v | 100 Hz |
| `/robot/joints/state` | joint, position_rad, velocity_rad_s, temperature_c | 100 Hz |
| `/robot/controller/state` | mode, speed_scaling, fault_code | 10 Hz |
| `/gripper/state` | width_mm, force_n, grip_detected, stale | 20 Hz |
| `/gripper/command` | target_width_mm, target_force_n, command_id | 20 Hz |
| `/plc/interlocks` | guard_closed, air_ok, part_present, cycle_permitted | 10 Hz |
| `/safety/state` | mode, estop_active, protective_stop | 10 Hz |
| `/power/state` | main_voltage_v, robot_current_a, controller_temp_c | 10 Hz |
| `/cycle/state` | cycle_id, phase, elapsed_s | 10 Hz |

File-level MCAP metadata uses six keys: `role`, `objective`, `firmware`,
`vehicle_type`, `sim`, and `location`.

The real laboratory track runs at 100 Hz. Isaac telemetry originates at 60 Hz;
paired sim-to-real validation logs may be 10 Hz. Conversion must preserve the
source rate and must not interpolate solely to make plots appear smoother.
