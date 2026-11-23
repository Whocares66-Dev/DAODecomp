#include "../../include/D3DDriver/D3DGraphicsCapabilitiesDriver.h"

namespace std {
struct wstring_storage {
    int pad0;
    union { wchar_t buf[8]; wchar_t* ptr; } u;
    unsigned int size;
    unsigned int cap;
};
}

namespace std {
class wstring : public wstring_storage {
public:
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& o);
    const wchar_t* c_str() const { const wchar_t* p = u.ptr; if (cap < 8) p = u.buf; return p; }
};
}

namespace EngineServices {
int Get();
}

namespace EngineServices {
void* GetLog();
}

namespace Stub {
bool ReturnFalse();
}

namespace ECLog {
void Log(void* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
}

namespace D3DDriver {
bool __cdecl NvapiStatusIsError(int status);
}

int __cdecl NvAPI_Initialize();

int __cdecl FUN_00A1E870(void* dev, unsigned int id);

int __cdecl FUN_00A1E7C8(void* buf, unsigned int* v);

int __cdecl FUN_00A1E7C2(void* buf, unsigned int* v);

int __cdecl FUN_00A1E86A(void* dev, void* s);

int __cdecl FUN_00A1E948(void* dev, int* a, int* b, int* c);

namespace AMDMultiGPU {
int __cdecl GetGPUCount();
}

#define DAO_LOG(line, ...) \
    if (!Stub::ReturnFalse() && EngineServices::Get()) \
        ECLog::Log(EngineServices::GetLog(), L".\\D3DGraphicsCapabilities.cpp", line, 0x1a, __VA_ARGS__)

// From src/Rendering/0x00867FB0_D3DDriver_D3DGraphicsCapabilitiesDriver_D3DGraphicsCapabilitiesDriver.cpp
// FUNCTION: 0x00867FB0
D3DDriver::D3DGraphicsCapabilitiesDriver::D3DGraphicsCapabilitiesDriver(D3DGraphicsDriver* driver)
    : D3DResetable(driver)
{
    unk158 = 0;
}

// From src/Rendering/0x00868060_D3DDriver_D3DGraphicsCapabilitiesDriver_D3DGraphicsCapabilitiesDriver.cpp
// FUNCTION: 0x00868060
D3DDriver::D3DGraphicsCapabilitiesDriver::~D3DGraphicsCapabilitiesDriver() {}

// From src/Rendering/0x0086E070_D3DDriver_D3DGraphicsCapabilitiesDriver_OnDeviceReset.cpp
// FUNCTION: 0x0086E070
void D3DDriver::D3DGraphicsCapabilitiesDriver::OnDeviceReset(IDirect3DDevice9* target)
{
    if (*(unsigned char*)((char*)this + 0x158) != 0) {
        typedef void (__stdcall *Fn)(IDirect3DDevice9*, void*);
        ((Fn)((void**)*(void**)target)[7])(target, (void*)((char*)this + 0x28));
    }
}

// From src/Rendering/0x0086E090_D3DDriver_D3DGraphicsCapabilitiesDriver_IsShaderModel.cpp
// FUNCTION: 0x0086E090
bool D3DDriver::D3DGraphicsCapabilitiesDriver::IsShaderModel(unsigned int version)
{
    if (vsMajorVer == version && psMajorVer == version)
        return true;
    return false;
}

// From src/Rendering/0x0086E0C0_D3DDriver_D3DGraphicsCapabilitiesDriver_SupportsShaderModel.cpp
// FUNCTION: 0x0086E0C0
bool D3DDriver::D3DGraphicsCapabilitiesDriver::SupportsShaderModel(unsigned int version)
{
    if (unkED >= version && unkF5 >= version)
        return true;
    return false;
}

// From src/Rendering/0x0086E110_D3DDriver_D3DGraphicsCapabilitiesDriver_Initialize.cpp
// FUNCTION: 0x0086E110
void D3DDriver::D3DGraphicsCapabilitiesDriver::Initialize(const D3DCAPS9* c)
{
    static std::wstring_storage s_adapterDescription;
    caps = *c;
    unk04 = *(int*)((char*)&caps + 0x58);
    unk08 = *(int*)((char*)&caps + 0x5c);
    unk0C = *(int*)((char*)&caps + 0x60);
    vendor = 2;
    gpuCount = 1;
    IDirect3DDevice9* dev = driver->device;
    if (dev) {
        char buf2[0x100], buf1[0x100];
        char idbuf[0x44c];
        D3DADAPTER_IDENTIFIER9& id = *(D3DADAPTER_IDENTIFIER9*)idbuf;
        unsigned int s[7];
        D3DDEVICE_CREATION_PARAMETERS cp;
        IDirect3D9* d3d;
        dev->GetCreationParameters(&cp);
        dev->GetDirect3D(&d3d);
        d3d->GetAdapterIdentifier(cp.AdapterOrdinal, 0, &id);
        static_cast<std::wstring&>(s_adapterDescription) = std::wstring(id.Description);
        DAO_LOG(0x68, L"Adapter is '%ls'", static_cast<std::wstring&>(s_adapterDescription).c_str());
        if (id.VendorId == 0x10de) {
            vendor = 0;
            if (D3DDriver::NvapiStatusIsError(NvAPI_Initialize()))
                goto fail;
            if (D3DDriver::NvapiStatusIsError(FUN_00A1E870(dev, 0x926239e2))) {
                DAO_LOG(0x79, L"Failed to register the nVidia driver.");
            }
            unsigned int lo, hi;
            if (D3DDriver::NvapiStatusIsError(FUN_00A1E7C8(buf1, &lo)))
                goto fail;
            if (D3DDriver::NvapiStatusIsError(FUN_00A1E7C2(buf2, &hi)))
                goto fail;
            s[0] = 0x1001c;
            if (FUN_00A1E86A(dev, s) == 0) {
                gpuCount = s[2];
            } else if (lo < hi) {
                gpuCount = hi - lo + 1;
            } else {
                gpuCount = 1;
            }
            DAO_LOG(0xaa, L"Detected %d Nvidia GPU(s) present.", gpuCount);
            unk14 = 0;
            int x, y, z;
            if (FUN_00A1E948(dev, &x, &y, &z) == 0 && (x != 0 || y != 0))
                unk14 = 1;
            goto done;
        }
        if (id.VendorId == 0x1002) {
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
    unk158 = 1;
}

