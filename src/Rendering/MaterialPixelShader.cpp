// The original translation unit of the object 0x004FCBE0..0x004FD030 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialShader.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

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
// From src/Rendering/0x004FCCE0_Graphics_MaterialShader_MaterialShader.cpp

// From src/Rendering/0x004FCBE0_Graphics_MaterialPixelShader_Create.cpp
// FUNCTION: 0x004FCBE0
bool Graphics::MaterialPixelShader::Create(Resources resource)
{
    if (deviceShader != 0)
    {
        GraphicsDriver *drv = GetSubmitDriver();
        drv->DestroyShader(deviceShader);
        deviceShader = 0;
    }
    deviceShader = (ShaderParameterSet *)driver->CreatePixelShaderFromBytecode(resource.Data());
    byteSize = resource.Size();
    return true;
}

// From src/Rendering/0x004FCC80_Graphics_MaterialPixelShader_Bind.cpp
// FUNCTION: 0x004FCC80
bool Graphics::MaterialPixelShader::Bind()
{
    GraphicsDriver *drv = GetCurrentDriver();
    drv->SetPixelShader(deviceShader);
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

namespace Graphics
{
// FUNCTION: 0x004FCCE0
MaterialShader::~MaterialShader()
{
}

// the exe folds this getter with MaterialSemantic::GetTechnique (0x004F6A80)
int MaterialShader::GetTechnique()
{
    return technique;
}

} // namespace Graphics
int Graphics::MaterialShader::s_nextSerial;

template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// FUNCTION: 0x004FCD60
template <> Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> *)v->Back())->operator=(0);
        v = &self->holders;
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
            GetSubmitDriver()->DestroyShader(deviceShader);
        }
    }
}

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
Graphics::ShaderParameterSet *Graphics::MaterialPixelShader::GetDeviceShader()
{
    return deviceShader;
}

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
ECBase::ECString *Graphics::MaterialShader::GetName()
{
    return &name;
}

// folded in the exe with G2DA::GetColumnCount (0x004ECF70)
int Graphics::MaterialShader::GetSerial() const
{
    return serial;
}

// FUNCTION: 0x004FCED0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From
// src/Rendering/0x004FCF50_Graphics_MaterialPixelShader_MaterialPixelShader.cpp
// FUNCTION: 0x004FCF50
Graphics::MaterialPixelShader::MaterialPixelShader(const ECBase::ECString *name) : MaterialShader(name, 2)
{
    deviceShader = 0;
}
