#include <iostream>

namespace armstrong {

struct PlcInterlocks {
    bool guard_closed = false;
    bool air_ok = false;
    bool part_present = false;
    bool cycle_permitted = false;
};

struct SafetyState {
    bool estop_active = false;
    bool protective_stop = false;
};

void publishSafety(const PlcInterlocks& plc, const SafetyState& safety)
{
    std::cout << "/plc/interlocks guard_closed=" << plc.guard_closed
              << " air_ok=" << plc.air_ok
              << " part_present=" << plc.part_present
              << " cycle_permitted=" << plc.cycle_permitted << "\n";
    std::cout << "/safety/state estop_active=" << safety.estop_active
              << " protective_stop=" << safety.protective_stop << "\n";
}

} // namespace armstrong
