#include <iostream>

namespace armstrong {

enum class CyclePhase {
    Idle,
    Approach,
    Grip,
    Transfer,
    Place,
    Recovery,
    Complete,
};

const char* phaseLabel(CyclePhase phase)
{
    switch (phase) {
    case CyclePhase::Idle:
        return "idle";
    case CyclePhase::Approach:
        return "approach";
    case CyclePhase::Grip:
        return "grip";
    case CyclePhase::Transfer:
        return "transfer";
    case CyclePhase::Place:
        return "place";
    case CyclePhase::Recovery:
        return "recovery";
    case CyclePhase::Complete:
        return "complete";
    }
    return "unknown";
}

void publishCycle(unsigned int cycle_id, CyclePhase phase, float elapsed_s)
{
    std::cout << "/cycle/state cycle_id=" << cycle_id
              << " phase=" << phaseLabel(phase)
              << " elapsed_s=" << elapsed_s << "\n";
}

} // namespace armstrong
