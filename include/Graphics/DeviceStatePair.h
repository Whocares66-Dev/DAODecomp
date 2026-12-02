#pragma once

namespace Graphics
{
// One (render state id, value) pair of a MaterialState's deviceStates and a
// MaterialStateOverride's states, 8 bytes. Not std::pair: AddDeviceState
// 0x004FA430 stores the id before it parses the value and never initialises
// the value slot, which std::pair's value-initialising constructor would.
struct DeviceStatePair
{
    int first;
    int second;
};
} // namespace Graphics
