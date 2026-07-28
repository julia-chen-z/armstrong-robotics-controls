#include <cmath>
#include <cstdint>
#include <iostream>

namespace armstrong {

struct GripperCommand {
    uint32_t command_id = 0;
    float target_width_mm = 100.0F;
    float target_force_n = 0.0F;
};

struct GripperState {
    float width_mm = 100.0F;
    float force_n = 0.0F;
    bool grip_detected = false;
    bool stale = false;
};

class GripperController {
public:
    void command(const GripperCommand& command)
    {
        command_ = command;
    }

    void updateFeedback(float width_mm, float force_n, uint64_t sample_time_ms)
    {
        state_.width_mm = width_mm;
        state_.force_n = force_n;
        state_.grip_detected = force_n > 8.0F && width_mm > 5.0F;
        last_feedback_ms_ = sample_time_ms;
    }

    void publish(uint64_t now_ms)
    {
        state_.stale = now_ms - last_feedback_ms_ > 250;
        std::cout << "/gripper/command command_id=" << command_.command_id
                  << " target_width_mm=" << command_.target_width_mm
                  << " target_force_n=" << command_.target_force_n << "\n";
        std::cout << "/gripper/state width_mm=" << state_.width_mm
                  << " force_n=" << state_.force_n
                  << " grip_detected=" << state_.grip_detected
                  << " stale=" << state_.stale << "\n";
    }

private:
    GripperCommand command_ {};
    GripperState state_ {};
    uint64_t last_feedback_ms_ = 0;
};

} // namespace armstrong
