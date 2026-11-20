// Candidate for 0x0086E110 D3DDriver::D3DGraphicsCapabilitiesDriver::Initialize.
#include <d3d9.h>
namespace std {
struct wstring_storage {
    int pad0;
    union { wchar_t buf[8]; wchar_t* ptr; } u;
    unsigned int size;
    unsigned int cap;
};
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
class D3DGraphicsDriver {
public:
    char pad[0x100];
    IDirect3DDevice9* device;
};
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

namespace Graphics {
class GraphicsCapabilitiesDriver {
public:
    virtual ~GraphicsCapabilitiesDriver() {}
    virtual void vf04() = 0;
    virtual void IsShaderModel() = 0;
    virtual void SupportsShaderModel() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    int unk04;
    int unk08;
    int unk0C;
    int gpuCount;
    unsigned char unk14;
    unsigned char pad15[3];
    int vendor;
};
}

namespace D3DDriver {
class D3DResetable {
public:
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset() = 0;
    virtual void OnDeviceLost() = 0;
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost;
    bool registered;
};

class D3DGraphicsCapabilitiesDriver : public Graphics::GraphicsCapabilitiesDriver, public D3DDriver::D3DResetable {
public:
    virtual ~D3DGraphicsCapabilitiesDriver();
    virtual void vf04();
    virtual void IsShaderModel();
    virtual void SupportsShaderModel();
    virtual void vf10();
    virtual void vf14();
    virtual void OnDeviceReset();
    virtual void OnDeviceLost();
    D3DCAPS9 caps;
    unsigned char unk158;
    void Initialize(const D3DCAPS9* c);
};
}

#define DAO_LOG(line, ...) \
    if (!Stub::ReturnFalse() && EngineServices::Get()) \
        ECLog::Log(EngineServices::GetLog(), L".\\D3DGraphicsCapabilities.cpp", line, 0x1a, __VA_ARGS__)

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
