#include "Graphics/MaterialState.h"

template<> void std::vector<Graphics::DeviceStatePair>::push_back(const Graphics::DeviceStatePair& value);  // 0x00564DA0, out of line

// FUNCTION: 0x004FA480
void Graphics::MaterialState::AddDeviceStatePair(void* pair)
{
    deviceStates.push_back(*static_cast<const DeviceStatePair*>(pair));
}
