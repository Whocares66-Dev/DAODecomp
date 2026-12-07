// The original translation unit of the object 0x004FD030..0x004FD420 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialPixelShader.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics
{
class VertexParams;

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
    virtual bool IsValid();
    virtual void ApplyParameters(void *visitor);
};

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

template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// FUNCTION: 0x004FD160
template <> Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> *)v->Back())->operator=(0);
        v = &self->holders;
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

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
Graphics::VertexParams *Graphics::MaterialVertexShader::GetDeviceShader()
{
    return deviceShader;
}

// folded in the exe with Graphics::MaterialPixelShader::IsValid (0x004FCCA0)
bool Graphics::MaterialVertexShader::IsValid()
{
    if (deviceShader == 0 || !deviceShader->IsValid())
        valid = false;
    return valid;
}

// folded in the exe with Graphics::MaterialPixelShader::GetMemoryFootprint (0x004FD110)
void Graphics::MaterialVertexShader::GetMemoryFootprint(int *total, int *video)
{
    *total = 0;
    *video = 0;
    *total += GetListByteSize() + sizeof(MaterialVertexShader);
    unsigned int t = *total + name.size() * 2;
    *total = t;
    *total = byteSize + t;
    *video += byteSize;
}

// FUNCTION: 0x004FD2C0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Rendering/0x004FD340_Graphics_MaterialVertexShader_MaterialVertexShader.cpp
// FUNCTION: 0x004FD340
Graphics::MaterialVertexShader::MaterialVertexShader(const ECBase::ECString *n) : MaterialShader(n, 1)
{
    deviceShader = 0;
}
