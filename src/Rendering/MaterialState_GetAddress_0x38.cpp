#include "Graphics/MaterialState.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/GraphicsDriver.h"
#include "G2DA.h"
#include <vector>

// FUNCTION: 0x00423DF0
ECBase::ECDynArray<Graphics::MaterialSamplerState> &Graphics::MaterialState::GetAddress_0x38()
{
    return samplerStates;
}
