#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialEffectParamTemp.h"

// FUNCTION: 0x0096CDA0
Graphics::MaterialParam *Graphics::MaterialEffectParamTemp::GetParam()
{
    return reinterpret_cast<MaterialParam *>(param);
}
