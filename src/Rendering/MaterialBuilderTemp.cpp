#include "ECBase/ECString.h"
#include "../../include/Graphics/MaterialBuilderTemp.h"

// From src/Rendering/0x00508D50_Graphics_MaterialBuilderTemp_MaterialBuilderTemp.cpp
// FUNCTION: 0x00508D50 Graphics::MaterialBuilderTemp::~MaterialBuilderTemp

// From src/Rendering/0x005095F0_Graphics_MaterialBuilderTemp_MaterialBuilderTemp.cpp
// FUNCTION: 0x005095F0
Graphics::MaterialBuilderTemp::MaterialBuilderTemp(unsigned int kind)
{
    this->kind = kind;
}

// From src/Rendering/0x0050C500_Graphics_MaterialBuilderTemp_SetName.cpp
// FUNCTION: 0x0050C500
void Graphics::MaterialBuilderTemp::SetName(const ECBase::ECString& name)
{
    *(ECBase::ECString*)((char*)this + 8) = name;
}
