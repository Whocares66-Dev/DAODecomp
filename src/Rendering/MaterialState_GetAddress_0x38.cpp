#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/GraphicsDriver.h"
#include "G2DA.h"
#include <vector>

// FUNCTION: 0x00423DF0
ECBase::ECDynArray<Graphics::MaterialSamplerState> &Graphics::MaterialState::GetSamplerStates()
{
    return samplerStates;
}

// folded in the exe with Console::ConsoleString::GetColor (0x00844A80)
ECBase::ECDynArray<Graphics::DeviceStatePair> &Graphics::MaterialState::GetDeviceStates()
{
    return deviceStates;
}

// folded in the exe with Stub::GetDword_0x4C (0x00424060)
unsigned int Graphics::MaterialState::GetSerial()
{
    return serial;
}
