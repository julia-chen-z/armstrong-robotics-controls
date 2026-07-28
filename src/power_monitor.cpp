#include <iostream>

namespace armstrong {

struct PowerState {
    float main_voltage_v = 0.0F;
    float robot_voltage_v = 0.0F;
    float robot_current_a = 0.0F;
    float io_current_a = 0.0F;
    float speed_scaling = 1.0F;
};

void publishPower(const PowerState& state)
{
    std::cout << "/power/state main_voltage_v=" << state.main_voltage_v
              << " robot_voltage_v=" << state.robot_voltage_v
              << " robot_current_a=" << state.robot_current_a
              << " io_current_a=" << state.io_current_a
              << " speed_scaling=" << state.speed_scaling << "\n";
}

} // namespace armstrong
