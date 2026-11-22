#include <windows.h>
#include <d3d9.h>
#include <stdlib.h>

#include "Graphics/GraphicsDriverManager.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

template<class T> struct StackReference { const T& value; StackReference(const T& v) : value(v) {} };
namespace Core { template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key); }

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int pad;
    T* first;
    T* last;
    T& at(unsigned i) { return (first == 0 || (unsigned)(last - first) <= i) ? s_default : first[i]; }
    unsigned size() { return first == 0 ? 0 : (unsigned)(last - first); }
    T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); T* p = first; return p[i]; }
    T& operator[](unsigned i) { if (first && i < size()) return ElementAt(i); return s_default; }
};
}

namespace std {
template<> struct vector<D3DDISPLAYMODE> {
    typedef D3DDISPLAYMODE T;
    static T s_default;
    int pad;
    T* first;
    T* last;
    T& at(unsigned i) { return (first == 0 || (unsigned)(last - first) <= i) ? s_default : first[i]; }
    unsigned size() { return first == 0 ? 0 : (unsigned)(last - first); }
    T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned i) { if (first && i < size()) return ElementAt(i); return s_default; }
};
}

namespace std {
template<> struct vector<D3DMULTISAMPLE_TYPE> {
    typedef D3DMULTISAMPLE_TYPE T;
    static T s_default;
    int pad;
    T* first;
    T* last;
    T& at(unsigned i) { return (first == 0 || (unsigned)(last - first) <= i) ? s_default : first[i]; }
    unsigned size() { return first == 0 ? 0 : (unsigned)(last - first); }
    T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); T* p = first; return p[i]; }
    T& operator[](unsigned i) { if (first && i < size()) return ElementAt(i); return s_default; }
};
}

struct D3DAdapterInfo {
    char pad[0x450];
    std::vector<D3DDISPLAYMODE> modes;
};
struct D3DDeviceInfo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DCAPS9 Caps;
};
struct D3DDeviceCombo {
    int deviceType;     // 0
    int adapter;        // 4
    D3DFORMAT backFmt;        // 8
    D3DFORMAT depthFmt;       // 0xc
    int windowed;       // 0x10
    std::vector<unsigned int> vec14;       // 0x14
    std::vector<D3DMULTISAMPLE_TYPE> msTypes;  // 0x24
    int pad30;
    ECBase::ECDynArray<unsigned int> msQuality; // 0x34
    int pad40[9];
    D3DAdapterInfo* device; // 0x64
    D3DDeviceInfo* caps;         // 0x68
};
struct Request {
    int deviceType;     // 0
    int adapter;        // 4
    D3DFORMAT backFmt;        // 8
    int flags;          // 0xc
    int width;          // 0x10
    int height;         // 0x14
    D3DFORMAT depthFmt;       // 0x18
    int pad1c;
    int msType;         // 0x20
    int msQuality;      // 0x24
    int pad28[2];
    int windowed;       // 0x30
    int pad34;
    unsigned vsync;     // 0x38
    int pad3c;
    int refresh;        // 0x40
};

namespace D3DDriver {

int GetFormatColorBits(int format);

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
    D3DGraphicsDriverManager();
    virtual void GetEnumeration();
    virtual void ApplyCreationParameterDefaults();
    virtual void ModeSatisfiesRequest();
    virtual float ScoreModeAgainstRequest(D3DDeviceCombo* a, Request* b, D3DDISPLAYMODE* c);
    virtual void FitCreationParametersToMode();
    virtual void ResetDevice();
    virtual void FindClosestDisplayResolution();
    virtual void FindBestCreationParameters();
    virtual ~D3DGraphicsDriverManager();
    virtual void AcquireGraphicsDriver();
    virtual void ReleaseDriver();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual void GetCurrentDriver();
    virtual void BuildExternalDeviceCaps();
    virtual void vf24();
    bool initialized;
    void* enumeration;
    void* driver;
    int driverRefCount;
    int bestAdapterIndex;
    int bestDeviceIndex;
    int bestComboIndex;
    int pad50[15];
    unsigned int videoMemoryMiB;
};

}

// FUNCTION: 0x00866410
float D3DDriver::D3DGraphicsDriverManager::ScoreModeAgainstRequest(D3DDeviceCombo* a, Request* b, D3DDISPLAYMODE* c)
{
    float score = 0.0f;
    if (a->deviceType == b->deviceType) {
        score = score + 1000.0;
    }
    if (a->adapter == b->adapter) {
        score = score + 100.0;
    }
    if (a->adapter == 1) {
        score = score + 0.10000000149011612;
    }
    int win = a->windowed;
    if (win == b->windowed) {
        score = score + 10.0;
    }
    int back = a->backFmt;
    if (back == b->backFmt) {
        score = score + 1.0;
    } else {
        double f = 0.8999999761581421 - (float)abs(GetFormatColorBits(back) - GetFormatColorBits(b->backFmt)) * 0.20000000298023224;
        float r = f > 0.0 ? f : 0.0;
        score = r + score;
    }
    if (win == 0) {
        int fmt = c->Format;
        unsigned bits = GetFormatColorBits(fmt);
        bool ok;
        if (bits >= 8) {
            ok = back == fmt;
        } else {
            ok = back == 0x15;
        }
        if (ok) {
            score = score + 0.10000000149011612;
        }
    }
    if (((b->flags & 0x80) != 0 || (b->flags & 0x40) != 0) && (a->caps->Caps.DevCaps & 0x10000) != 0) {
        score = score + 1.0;
    }
    if ((a->caps->Caps.DevCaps & 0x10000) != 0) {
        score = score + 0.10000000149011612;
    }
    bool found = false;
    unsigned n = a->device->modes.size();
    unsigned i = 0;
    if (n > 0) {
        do {
            D3DDISPLAYMODE m = a->device->modes[i];
            if (m.Format == a->backFmt && m.Width == b->width && m.Height == b->height) {
                found = true;
            }
            i++;
        } while (i < n);
        if (found) {
            score = score + 1.0;
        }
    }
    int depth = a->depthFmt;
    if (depth == b->depthFmt) {
        score = score + 1.0;
    } else {
        double f = 0.8999999761581421 - (float)abs(GetFormatColorBits(depth) - GetFormatColorBits(b->depthFmt)) * 0.20000000298023224;
        float r = f > 0.0 ? f : 0.0;
        score = r + score;
    }
    if (depth == a->backFmt) {
        score = score + 0.10000000149011612;
    }
    n = a->msTypes.size();
    i = 0;
    if (n > 0) {
        do {
            D3DMULTISAMPLE_TYPE t = a->msTypes[i];
            unsigned q = a->msQuality[i];
            if (t == b->msType && q >= (unsigned)b->msQuality) {
                score = score + 1.0;
                break;
            }
            i++;
        } while (i < n);
    }
    if (Core::VectorContains(a->vec14, StackReference<unsigned int>(b->vsync))) {
        score = score + 1.0;
    }
    found = false;
    n = a->device->modes.size();
    i = 0;
    if (n > 0) {
        do {
            D3DDISPLAYMODE m = a->device->modes[i];
            if (m.Format == a->backFmt && m.RefreshRate == (unsigned)b->refresh) {
                found = true;
            }
            i++;
        } while (i < n);
        if (found) {
            score = score + 1.0;
        }
    }
    return score;
}





