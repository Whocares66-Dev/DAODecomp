#include "PCH/GraphicsPCH.h"
#include "Renderer/ShaderControlBooleans.h"

// From src/Rendering/0x004F2530_Renderer_ShaderControlBooleans_GetData.cpp
// FUNCTION: 0x004F2530
void Renderer::ShaderControlBooleans::GetData(void **outData, unsigned int *outSize)
{
    *outData = values;
    *outSize = 0x18;
}

// From src/Rendering/0x004F2550_Renderer_ShaderControlBooleans_SetBoolean.cpp
// FUNCTION: 0x004F2550
void Renderer::ShaderControlBooleans::SetBoolean(unsigned int index, bool asFloat, bool value)
{
    if (asFloat)
    {
        float f;
        if (value)
        {
            f = 1.0f;
        }
        else
        {
            f = 0.0f;
        }
        *(float *)&values[index] = f;
        return;
    }
    values[index] = (value != false) ? 1u : 0u;
}
