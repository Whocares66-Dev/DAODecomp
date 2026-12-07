// The original translation unit of the object 0x004FD030..0x004FD420 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialPixelShader.h"
#include "D3DDriver/D3DVertexShader.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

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
    deviceShader = driver->CreateVertexShaderFromBytecode(static_cast<unsigned long *>(resource.Data()));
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
        deviceShader->GetMemoryFootprint(static_cast<MemoryFootprintTally *>(arg));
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

template <> bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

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
Graphics::VertexShader *Graphics::MaterialVertexShader::GetDeviceShader()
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

// FUNCTION: 0x004FD2C0 Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader>::SynchSafePointerList

// From
// src/Rendering/0x004FD340_Graphics_MaterialVertexShader_MaterialVertexShader.cpp
// FUNCTION: 0x004FD340
Graphics::MaterialVertexShader::MaterialVertexShader(const ECBase::ECString *n) : MaterialShader(n, 1)
{
    deviceShader = 0;
}
