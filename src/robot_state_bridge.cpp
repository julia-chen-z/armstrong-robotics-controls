#include <array>
#include <cstdint>
#include <iostream>

namespace armstrong {

struct JointState {
    float setpoint_position_rad = 0.0F;
    float setpoint_velocity_rad_s = 0.0F;
    float position_rad = 0.0F;
    float velocity_rad_s = 0.0F;
    float effort_torque_nm = 0.0F;
    float effort_current_a = 0.0F;
    float temperature_c = 0.0F;
};

class RobotStateBridge {
public:
    void updateJoint(uint8_t joint, const JointState& state)
    {
        joints_.at(joint) = state;
    }

    void publish() const
    {
        for (std::size_t joint = 0; joint < joints_.size(); ++joint) {
            const auto& state = joints_[joint];
            std::cout << "/robot/joints/setpoint joint=" << joint
                      << " position_rad=" << state.setpoint_position_rad
                      << " velocity_rad_s=" << state.setpoint_velocity_rad_s << "\n";
            std::cout << "/robot/joints/effort joint=" << joint
                      << " torque_nm=" << state.effort_torque_nm
                      << " current_a=" << state.effort_current_a << "\n";
            std::cout << "/robot/joints/state joint=" << joint
                      << " position_rad=" << state.position_rad
                      << " velocity_rad_s=" << state.velocity_rad_s
                      << " temperature_c=" << state.temperature_c << "\n";
        }
    }

private:
    std::array<JointState, 6> joints_ {};
};

} // namespace armstrong
