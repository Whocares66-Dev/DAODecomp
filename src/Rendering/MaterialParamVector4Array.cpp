#include "Graphics/MaterialParamVector4Array.h"

// From src/Rendering/0x00510200_Graphics_MaterialParamVector4Array_Create.cpp
// FUNCTION: 0x00510200
void *Graphics::MaterialParamVector4Array::Create(const void *name)
{
    return new MaterialParamVector4Array(name);
}

int Graphics::MaterialParamVector4Array::GetType()
{
    return 3;
}
