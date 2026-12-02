#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialParam.h"
#include <string.h>

template <>
void std::vector<Graphics::MaterialParameterBlock::Range>::push_back(const Graphics::MaterialParameterBlock::Range &);

namespace
{
__forceinline void CopyRange(const Graphics::MaterialParameterBlock *block, const unsigned short &offset,
                             const unsigned short &count, const void *data, unsigned int bytes)
{
    memcpy(reinterpret_cast<void *>((offset << 4) + block->parameterOffset +
                                    reinterpret_cast<unsigned int>(Graphics::MaterialPass::s_parameterPoolBlock)),
           data, bytes < static_cast<unsigned int>(count << 4) ? bytes : static_cast<unsigned int>(count << 4));
}
} // namespace

// FUNCTION: 0x0050FB30
void Graphics::MaterialParameterBlock::WriteParameter(void *param, void *src, unsigned int bytes)
{
    const MaterialParam *parameter = static_cast<const MaterialParam *>(param);
    if (parameter->vertexShaderHandle != 0)
    {
        CopyRange(this, parameter->s10, parameter->vertexRegisterCount, src, bytes);
    }
    if (parameter->pixelShaderHandle != 0)
    {
        CopyRange(this, parameter->s16, parameter->pixelRegisterCount, src, bytes);
    }
}

// From
// src/Rendering/0x0050FBC0_Graphics_MaterialParameterBlock_WriteFloatParameter.cpp
// FUNCTION: 0x0050FBC0
void Graphics::MaterialParameterBlock::WriteFloatParameter(void *param, void *src)
{
    WriteParameter(param, src, 4);
}

// From
// src/Rendering/0x0050FEB0_Graphics_MaterialParameterBlock_WriteVector4Parameter.cpp
// FUNCTION: 0x0050FEB0
void Graphics::MaterialParameterBlock::WriteVector4Parameter(void *param, const void *data)
{
    WriteParameter(param, (void *)data, 0x10);
}
