// The original translation unit of the object 0x0086E070..0x0086E490 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"
#include "ECBase/ECString.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "AMDMultiGPU.h"
#include "Diagnostics.h"
#include "NVAPI_unit_01.h"
#include "Graphics/ISceneInstance.h"

#define DAO_LOG(line, ...)                                                                                             \
    if (!IsLogSuppressed() && EngineServices::Get())                                                                   \
    ECLog::Log(EngineServices::GetLog(), L".\\D3DGraphicsCapabilities.cpp", line, 0x1a, __VA_ARGS__)

namespace D3DDriver
{
// FUNCTION: 0x0086E020
bool NvapiStatusIsError(int status)
{
    char buf[0x40];
    if (status == 0)
    {
        return false;
    }
    NvAPI_GetErrorMessage(status, buf);
    return true;
}
} // namespace D3DDriver

// From
// src/Rendering/0x0086E070_D3DDriver_D3DGraphicsCapabilitiesDriver_OnDeviceReset.cpp
// FUNCTION: 0x0086E070
void D3DDriver::D3DGraphicsCapabilitiesDriver::OnDeviceReset(IDirect3DDevice9 *target)
{
    if (capsInitialized != 0)
    {
        target->GetDeviceCaps(&caps);
    }
}

// From
// src/Rendering/0x0086E090_D3DDriver_D3DGraphicsCapabilitiesDriver_IsShaderModel.cpp
// FUNCTION: 0x0086E090
bool D3DDriver::D3DGraphicsCapabilitiesDriver::IsShaderModel(unsigned int version)
{
    if (D3DSHADER_VERSION_MAJOR(caps.VertexShaderVersion) == version &&
        D3DSHADER_VERSION_MAJOR(caps.PixelShaderVersion) == version)
        return true;
    return false;
}

// From
// src/Rendering/0x0086E0C0_D3DDriver_D3DGraphicsCapabilitiesDriver_SupportsShaderModel.cpp
// FUNCTION: 0x0086E0C0
bool D3DDriver::D3DGraphicsCapabilitiesDriver::SupportsShaderModel(unsigned int version)
{
    if (D3DSHADER_VERSION_MAJOR(caps.VertexShaderVersion) >= version &&
        D3DSHADER_VERSION_MAJOR(caps.PixelShaderVersion) >= version)
        return true;
    return false;
}

// FUNCTION: 0x0086E0F0
Graphics::ICamera *Graphics::ISceneInstance::GetCamera()
{
    return camera;
}

// From
// src/Rendering/0x0086E110_D3DDriver_D3DGraphicsCapabilitiesDriver_Initialize.cpp
// FUNCTION: 0x00AD3BF0 `dynamic initializer for 's_adapterDescription''
// FUNCTION: 0x00AD8C20 `dynamic atexit destructor for 's_adapterDescription''
static ECBase::ECString s_adapterDescription;

// FUNCTION: 0x0086E110
void D3DDriver::D3DGraphicsCapabilitiesDriver::Initialize(const D3DCAPS9 *c)
{
    caps = *c;
    maxTextureWidth = caps.MaxTextureWidth;
    maxTextureHeight = caps.MaxTextureHeight;
    maxVolumeExtent = caps.MaxVolumeExtent;
    vendor = 2;
    gpuCount = 1;
    IDirect3DDevice9 *dev = driver->device;
    bool detected = false;
    if (dev)
    {
        void *physicalGPUs[64], *logicalGPUs[64];
        D3DADAPTER_IDENTIFIER9 id;
        unsigned int s[7];
        D3DDEVICE_CREATION_PARAMETERS cp;
        IDirect3D9 *d3d;
        dev->GetCreationParameters(&cp);
        dev->GetDirect3D(&d3d);
        d3d->GetAdapterIdentifier(cp.AdapterOrdinal, 0, &id);
        s_adapterDescription = ECBase::ECString(id.Description);
        DAO_LOG(0x68, L"Adapter is '%ls'", s_adapterDescription.c_str());
        if (id.VendorId == 0x10de)
        {
            vendor = 0;
            if (!D3DDriver::NvapiStatusIsError(NvAPI_Initialize()))
            {
                if (D3DDriver::NvapiStatusIsError(NvAPI_D3D_RegisterApp(dev, 0x926239e2)))
                {
                    DAO_LOG(0x79, L"Failed to register the nVidia driver.");
                }
                unsigned int logicalCount, physicalCount;
                if (!D3DDriver::NvapiStatusIsError(NvAPI_EnumLogicalGPUs(logicalGPUs, &logicalCount)) &&
                    !D3DDriver::NvapiStatusIsError(NvAPI_EnumPhysicalGPUs(physicalGPUs, &physicalCount)))
                {
                    s[0] = 0x1001c;
                    if (NvAPI_D3D_GetCurrentSLIState(dev, s) == 0)
                    {
                        gpuCount = s[2];
                    }
                    else if (logicalCount < physicalCount)
                    {
                        gpuCount = physicalCount - logicalCount + 1;
                    }
                    else
                    {
                        gpuCount = 1;
                    }
                    DAO_LOG(0xaa, L"Detected %d Nvidia GPU(s) present.", gpuCount);
                    aaOverrideEnabled = 0;
                    int x, y, z;
                    if (NvAPI_D3D9_QueryAAOverrideMode(dev, &x, &y, &z) == 0 && (x != 0 || y != 0))
                        aaOverrideEnabled = 1;
                    detected = true;
                }
            }
        }
        else if (id.VendorId == 0x1002)
        {
            vendor = 1;
            int n = AMDMultiGPU::GetGPUCount();
            if (n < 1)
                gpuCount = 1;
            else
                gpuCount = n;
            DAO_LOG(0xc5, L"Detected %d ATI GPU(s) present.", gpuCount);
            detected = true;
        }
        else
        {
            vendor = 2;
            DAO_LOG(0xca, L"Unrecognized vendor ID, assuming single GPU present.");
            gpuCount = 1;
            detected = true;
        }
    }
    if (!detected)
    {
        DAO_LOG(0xd4, L"Failed trying to query number of GPUs. Assuming a single-GPU system.");
        gpuCount = 1;
    }
    capsInitialized = 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool D3DDriver::D3DGraphicsCapabilitiesDriver::vf04()
{
    return true;
}

// folded in the exe with Stub::GetDword_0xC0 (0x0086E0F0)
unsigned int D3DDriver::D3DGraphicsCapabilitiesDriver::GetMaxSimultaneousTextures()
{
    return caps.MaxSimultaneousTextures;
}

// folded in the exe with Stub::GetDword_0x94 (0x0086E100)
unsigned int D3DDriver::D3DGraphicsCapabilitiesDriver::GetMaxAnisotropy()
{
    return caps.MaxAnisotropy;
}
