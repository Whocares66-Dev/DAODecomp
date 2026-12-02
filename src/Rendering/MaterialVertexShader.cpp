#include "Graphics/MaterialVertexShader.h"
#include "Graphics/GraphicsDriver.h"

namespace Graphics
{
class VertexParams;
} // namespace Graphics

namespace Graphics
{
class VertexParams
{
  public:
    virtual void unkSlot00();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual void unkSlot09();
    virtual void ApplyParameters(void *visitor);
};
} // namespace Graphics

// From src/Rendering/0x004FD030_Graphics_MaterialVertexShader_Create.cpp
// FUNCTION: 0x004FD030
bool Graphics::MaterialVertexShader::Create(Resources resource)
{
    if (deviceShader != 0)
    {
        GraphicsDriver *submit = GetSubmitDriver();
        submit->DestroyShader(deviceShader);
        deviceShader = 0;
    }
    deviceShader = (VertexParams *)driver->CreateVertexShaderFromBytecode(resource.Data());
    byteSize = resource.Size();
    return true;
}

// From src/Rendering/0x004FD0D0_Graphics_MaterialVertexShader_Bind.cpp
// FUNCTION: 0x004FD0D0
bool Graphics::MaterialVertexShader::Bind()
{
    GetCurrentDriver()->SetVertexShader(deviceShader);
    return true;
}

// From
// src/Rendering/0x004FD0F0_Graphics_MaterialVertexShader_ApplyParameters.cpp
// FUNCTION: 0x004FD0F0
void Graphics::MaterialVertexShader::ApplyParameters(void *arg)
{
    if (deviceShader != 0)
    {
        deviceShader->ApplyParameters(arg);
    }
}

// From
// src/Rendering/0x004FD220_Graphics_MaterialVertexShader_MaterialVertexShader.cpp
// FUNCTION: 0x004FD220
Graphics::MaterialVertexShader::~MaterialVertexShader()
{

    if (deviceShader != 0)
    {
        GetSubmitDriver()->DestroyShader(deviceShader);
    }
}

// From
// src/Rendering/0x004FD340_Graphics_MaterialVertexShader_MaterialVertexShader.cpp
// FUNCTION: 0x004FD340
Graphics::MaterialVertexShader::MaterialVertexShader(const ECBase::ECString *n) : MaterialShader(n, 1)
{
    deviceShader = 0;
}
