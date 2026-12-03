#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"
#include "ECBase/ECString.h"

namespace EngineServices
{
int Get();
}

namespace EngineServices
{
void *GetLog();
}

#include "Stub.h"

namespace ECLog
{
void Log(void *log, const wchar_t *file, int line, unsigned short level, const wchar_t *fmt, ...);
}

namespace D3DDriver
{
bool __cdecl NvapiStatusIsError(int status);
}

int __cdecl NvAPI_Initialize();

int __cdecl FUN_00A1E870(void *dev, unsigned int id);

int __cdecl FUN_00A1E7C8(void *buf, unsigned int *v);

int __cdecl FUN_00A1E7C2(void *buf, unsigned int *v);

int __cdecl FUN_00A1E86A(void *dev, void *s);

int __cdecl FUN_00A1E948(void *dev, int *a, int *b, int *c);

namespace AMDMultiGPU
{
int __cdecl GetGPUCount();
}

#define DAO_LOG(line, ...)                                                                                             \
    if (!Stub::ReturnFalse() && EngineServices::Get())                                                                 \
    ECLog::Log(EngineServices::GetLog(), L".\\D3DGraphicsCapabilities.cpp", line, 0x1a, __VA_ARGS__)

// From
// src/Rendering/0x00867FB0_D3DDriver_D3DGraphicsCapabilitiesDriver_D3DGraphicsCapabilitiesDriver.cpp
// The base destructor, emitted here as the out-of-line copy the constructor's and destructor's unwind
// funclets jump to.
// FUNCTION: 0x00867F80 Graphics::GraphicsCapabilitiesDriver::~GraphicsCapabilitiesDriver

// FUNCTION: 0x00867FB0
D3DDriver::D3DGraphicsCapabilitiesDriver::D3DGraphicsCapabilitiesDriver(D3DGraphicsDriver *driver)
    : D3DResetable(driver)
{
    capsInitialized = 0;
}

// From
// src/Rendering/0x00868060_D3DDriver_D3DGraphicsCapabilitiesDriver_D3DGraphicsCapabilitiesDriver.cpp
// FUNCTION: 0x00868060
D3DDriver::D3DGraphicsCapabilitiesDriver::~D3DGraphicsCapabilitiesDriver()
{
}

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
    if (vertexShaderMajorVersion == version && pixelShaderMajorVersion == version)
        return true;
    return false;
}

// From
// src/Rendering/0x0086E0C0_D3DDriver_D3DGraphicsCapabilitiesDriver_SupportsShaderModel.cpp
// FUNCTION: 0x0086E0C0
bool D3DDriver::D3DGraphicsCapabilitiesDriver::SupportsShaderModel(unsigned int version)
{
    if (vertexShaderMajorVersion >= version && pixelShaderMajorVersion >= version)
        return true;
    return false;
}

// From
// src/Rendering/0x0086E110_D3DDriver_D3DGraphicsCapabilitiesDriver_Initialize.cpp
// FUNCTION: 0x0086E110
void D3DDriver::D3DGraphicsCapabilitiesDriver::Initialize(const D3DCAPS9 *c)
{
    static char s_adapterDescription[sizeof(ECBase::ECString)];
    caps = *c;
    maxTextureWidth = caps.MaxTextureWidth;
    maxTextureHeight = caps.MaxTextureHeight;
    maxVolumeExtent = caps.MaxVolumeExtent;
    vendor = 2;
    gpuCount = 1;
    IDirect3DDevice9 *dev = driver->device;
    if (dev)
    {
        char buf2[0x100], buf1[0x100];
        char idbuf[0x44c];
        D3DADAPTER_IDENTIFIER9 &id = *(D3DADAPTER_IDENTIFIER9 *)idbuf;
        unsigned int s[7];
        D3DDEVICE_CREATION_PARAMETERS cp;
        IDirect3D9 *d3d;
        dev->GetCreationParameters(&cp);
        dev->GetDirect3D(&d3d);
        d3d->GetAdapterIdentifier(cp.AdapterOrdinal, 0, &id);
        *reinterpret_cast<ECBase::ECString *>(s_adapterDescription) = ECBase::ECString(id.Description);
        DAO_LOG(0x68, L"Adapter is '%ls'", reinterpret_cast<ECBase::ECString *>(s_adapterDescription)->c_str());
        if (id.VendorId == 0x10de)
        {
            vendor = 0;
            if (D3DDriver::NvapiStatusIsError(NvAPI_Initialize()))
                goto fail;
            if (D3DDriver::NvapiStatusIsError(FUN_00A1E870(dev, 0x926239e2)))
            {
                DAO_LOG(0x79, L"Failed to register the nVidia driver.");
            }
            unsigned int lo, hi;
            if (D3DDriver::NvapiStatusIsError(FUN_00A1E7C8(buf1, &lo)))
                goto fail;
            if (D3DDriver::NvapiStatusIsError(FUN_00A1E7C2(buf2, &hi)))
                goto fail;
            s[0] = 0x1001c;
            if (FUN_00A1E86A(dev, s) == 0)
            {
                gpuCount = s[2];
            }
            else if (lo < hi)
            {
                gpuCount = hi - lo + 1;
            }
            else
            {
                gpuCount = 1;
            }
            DAO_LOG(0xaa, L"Detected %d Nvidia GPU(s) present.", gpuCount);
            unk14 = 0;
            int x, y, z;
            if (FUN_00A1E948(dev, &x, &y, &z) == 0 && (x != 0 || y != 0))
                unk14 = 1;
            goto done;
        }
        if (id.VendorId == 0x1002)
        {
            vendor = 1;
            int n = AMDMultiGPU::GetGPUCount();
            if (n < 1)
                gpuCount = 1;
            else
                gpuCount = n;
            DAO_LOG(0xc5, L"Detected %d ATI GPU(s) present.", gpuCount);
            goto done;
        }
        vendor = 2;
        DAO_LOG(0xca, L"Unrecognized vendor ID, assuming single GPU present.");
        gpuCount = 1;
        goto done;
    }
fail:
    DAO_LOG(0xd4, L"Failed trying to query number of GPUs. Assuming a single-GPU system.");
    gpuCount = 1;
done:
    capsInitialized = 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool D3DDriver::D3DGraphicsCapabilitiesDriver::vf04()
{
    return true;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DGraphicsCapabilitiesDriver::OnDeviceLost(int)
{}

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
