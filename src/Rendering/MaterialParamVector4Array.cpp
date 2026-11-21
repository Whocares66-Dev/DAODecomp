#include "../../include/Graphics/MaterialParamVector4Array.h"

// From src/Rendering/0x00510030_Graphics_MaterialParamVector4Array_MaterialParamVector4Array.cpp
// FUNCTION: 0x00510030
Graphics::MaterialParamVector4Array::MaterialParamVector4Array(const void* name)
    : MaterialParam(0)
{
    SetName((void*)name);
}

// From src/Rendering/0x00510200_Graphics_MaterialParamVector4Array_Create.cpp
// FUNCTION: 0x00510200
void* Graphics::MaterialParamVector4Array::Create(const void* name)
{
    return new MaterialParamVector4Array(name);
}
