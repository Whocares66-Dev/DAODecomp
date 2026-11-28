#include "Graphics/MaterialVertexShader.h"

namespace Graphics
{
class VertexParams;
class Driver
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
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void unkSlot12();
    virtual void unkSlot13();
    virtual void unkSlot14();
    virtual void unkSlot15();
    virtual void unkSlot16();
    virtual void unkSlot17();
    virtual void unkSlot18();
    virtual void unkSlot19();
    virtual void unkSlot20();
    virtual void unkSlot21();
    virtual void unkSlot22();
    virtual void unkSlot23();
    virtual void unkSlot24();
    virtual void unkSlot25();
    virtual void unkSlot26();
    virtual void unkSlot27();
    virtual void unkSlot28();
    virtual void unkSlot29();
    virtual void unkSlot30();
    virtual void unkSlot31();
    virtual void unkSlot32();
    virtual void unkSlot33();
    virtual void unkSlot34();
    virtual VertexParams *unkSlot35(void *data);
    virtual void unkSlot36(void *value);
    virtual void unkSlot37();
    virtual void unkSlot38(void *value);
};
} // namespace Graphics

namespace Graphics
{
void *__cdecl GetCurrentDriver();
}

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

namespace Graphics
{
Driver *__cdecl GetSubmitDriver();
}

// From src/Rendering/0x004FD030_Graphics_MaterialVertexShader_Create.cpp
// FUNCTION: 0x004FD030
bool Graphics::MaterialVertexShader::Create(Resources resource)
{
    if (deviceShader != 0)
    {
        Driver *submit = (Driver *)GetSubmitDriver();
        submit->unkSlot36(deviceShader);
        deviceShader = 0;
    }
    deviceShader = ((Driver *)driver)->unkSlot35(resource.Data());
    byteSize = resource.Size();
    return true;
}

// From src/Rendering/0x004FD0D0_Graphics_MaterialVertexShader_Bind.cpp
// FUNCTION: 0x004FD0D0
bool Graphics::MaterialVertexShader::Bind()
{
    Driver *current = (Driver *)GetCurrentDriver();
    current->unkSlot38(deviceShader);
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
        GetSubmitDriver()->unkSlot36(deviceShader);
    }
}

// From
// src/Rendering/0x004FD340_Graphics_MaterialVertexShader_MaterialVertexShader.cpp
// FUNCTION: 0x004FD340
Graphics::MaterialVertexShader::MaterialVertexShader(const ECBase::ECString *n) : MaterialShader(n, 1)
{
    deviceShader = 0;
}
