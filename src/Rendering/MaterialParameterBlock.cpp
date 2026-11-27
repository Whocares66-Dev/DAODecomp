#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialPass.h"

// FUNCTION: 0x00505F00
void Graphics::MaterialParameterBlock::Allocate(unsigned int registers)
{
    parameterOffset = MaterialPass::AllocParameterBytes(registers << 4);
}

// From src/Rendering/0x0050FBC0_Graphics_MaterialParameterBlock_WriteFloatParameter.cpp
// FUNCTION: 0x0050FBC0
void Graphics::MaterialParameterBlock::WriteFloatParameter(void* param, void* src)
{
    WriteParameter(param, src, 4);
}

// From src/Rendering/0x0050FEB0_Graphics_MaterialParameterBlock_WriteVector4Parameter.cpp
// FUNCTION: 0x0050FEB0
void Graphics::MaterialParameterBlock::WriteVector4Parameter(void* param, const void* data)
{
    WriteParameter(param, (void*)data, 0x10);
}
