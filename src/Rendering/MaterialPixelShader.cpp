// The original translation unit of the object 0x004FCBE0..0x004FD030 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DPixelShader.h"
#include "Graphics/MaterialShader.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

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
    deviceShader = driver->CreatePixelShaderFromBytecode(resource.Data());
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
        deviceShader->GetMemoryFootprint(static_cast<MemoryFootprintTally *>(visitor));
    }
}

// Folded with MaterialVertexShader::GetMemoryFootprint at 0x004FD110.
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

namespace Graphics
{
// FUNCTION: 0x004FCCE0
MaterialShader::~MaterialShader()
{
}

// Called explicitly by MaterialPass after virtual validation. Folded with
// FrameBufferResource::IsValid at 0x0045F1C0 (mov al,[ecx+28h], ret).
bool MaterialShader::IsValid()
{
    return valid;
}

// the exe folds this getter with MaterialSemantic::GetTechnique (0x004F6A80)
int MaterialShader::GetTechnique()
{
    return technique;
}

} // namespace Graphics
int Graphics::MaterialShader::s_nextSerial;

// FUNCTION: 0x004FCD60 Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader>::~SynchSafePointerList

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
Graphics::PixelShader *Graphics::MaterialPixelShader::GetDeviceShader()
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

// FUNCTION: 0x004FCED0 Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader>::SynchSafePointerList

// From
// src/Rendering/0x004FCF50_Graphics_MaterialPixelShader_MaterialPixelShader.cpp
// FUNCTION: 0x004FCF50
Graphics::MaterialPixelShader::MaterialPixelShader(const ECBase::ECString *name) : MaterialShader(name, 2)
{
    deviceShader = 0;
}
