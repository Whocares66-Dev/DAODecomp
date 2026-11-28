#include "Graphics/MaterialPixelShader.h"

namespace Graphics
{
// the driver's pixel shader object (D3DDriver::D3DPixelShader): slot 9 tests
// it, slot 11 applies its parameters
class ShaderParameterSet
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual bool IsValid();
    virtual void vf10();
    virtual void ApplyParameters(void *visitor);
};
} // namespace Graphics

namespace Graphics
{
class Driver
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual ShaderParameterSet *vf33(void *data);
    virtual void vf34();
    virtual void vf35();
    virtual void vf36(void *handle);
    virtual void SetStateValue(ShaderParameterSet *value);
};
} // namespace Graphics

namespace Graphics
{
void *GetSubmitDriver();
}

namespace Graphics
{
void *__cdecl GetCurrentDriver();
}

// From src/Rendering/0x004FCBE0_Graphics_MaterialPixelShader_Create.cpp
// FUNCTION: 0x004FCBE0
bool Graphics::MaterialPixelShader::Create(Resources resource)
{
    if (deviceShader != 0)
    {
        Driver *drv = (Driver *)GetSubmitDriver();
        drv->vf36(deviceShader);
        deviceShader = 0;
    }
    deviceShader = ((Driver *)driver)->vf33(resource.Data());
    byteSize = resource.Size();
    return true;
}

// From src/Rendering/0x004FCC80_Graphics_MaterialPixelShader_Bind.cpp
// FUNCTION: 0x004FCC80
bool Graphics::MaterialPixelShader::Bind()
{
    Driver *drv = (Driver *)GetCurrentDriver();
    drv->SetStateValue(deviceShader);
    return true;
}

// From src/Rendering/0x004FCCA0_Graphics_MaterialPixelShader_IsValid.cpp
// FUNCTION: 0x004FCCA0
bool Graphics::MaterialPixelShader::IsValid()
{
    if (deviceShader == 0 || !deviceShader->IsValid())
        valid = false;
    return valid;
}

// From
// src/Rendering/0x004FCCC0_Graphics_MaterialPixelShader_ApplyParameters.cpp
// FUNCTION: 0x004FCCC0
void Graphics::MaterialPixelShader::ApplyParameters(void *visitor)
{
    if (deviceShader != 0)
    {
        deviceShader->ApplyParameters(visitor);
    }
}

// From
// src/Rendering/0x004FCE20_Graphics_MaterialPixelShader_MaterialPixelShader.cpp
// FUNCTION: 0x004FCE20
Graphics::MaterialPixelShader::~MaterialPixelShader()
{
    if (deviceShader != 0)
    {
        if (deviceShader->IsValid() == 1)
        {
            ((Driver *)GetSubmitDriver())->vf36(deviceShader);
        }
    }
}

// From
// src/Rendering/0x004FCF50_Graphics_MaterialPixelShader_MaterialPixelShader.cpp
// FUNCTION: 0x004FCF50
Graphics::MaterialPixelShader::MaterialPixelShader(const ECBase::ECString *name) : MaterialShader(name, 2)
{
    deviceShader = 0;
}

// From
// src/Rendering/0x004FD110_Graphics_MaterialPixelShader_GetMemoryFootprint.cpp
// FUNCTION: 0x004FD110
void Graphics::MaterialPixelShader::GetMemoryFootprint(int *total, int *video)
{
    *total = 0;
    *video = 0;
    *total += GetListByteSize() + sizeof(MaterialPixelShader);
    unsigned int t = *total + name.size() * 2;
    *total = t;
    *total = byteSize + t;
    *video += byteSize;
}
