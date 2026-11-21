#include <d3d9.h>
#include <stdlib.h>

#include "Graphics/GraphicsDriverManager.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std { template<> struct vector<D3DDISPLAYMODE> {
    typedef D3DDISPLAYMODE T;
    int unk0;
    T* begin;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { return begin == 0 ? 0 : end - begin; }
    __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
    __forceinline T& operator[](unsigned i) { if (begin && i < size()) return ElementAt(i); return s_default; }
}; }

class D3DAdapterInfo {
public:
    int pad0[0x450 / 4];
    std::vector<D3DDISPLAYMODE> modes;
};

struct D3DDeviceCombo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    BOOL isWindowed10;
    int pad14[(0x64 - 0x14) / 4];
    D3DAdapterInfo* unk64;
};

namespace D3DDriver {

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
    D3DGraphicsDriverManager();
    virtual void GetEnumeration();
    virtual void ApplyCreationParameterDefaults();
    virtual void ModeSatisfiesRequest();
    virtual void ScoreModeAgainstRequest();
    virtual void FitCreationParametersToMode();
    virtual void ResetDevice();
    virtual bool FindClosestDisplayResolution(D3DDeviceCombo* req, D3DDISPLAYMODE wanted, D3DDISPLAYMODE* out);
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
    bool initialized;          // +0x34
    void* enumeration;         // +0x38
    void* driver;              // +0x3C
    int driverRefCount;        // +0x40
    int bestAdapterIndex;      // +0x44
    int bestDeviceIndex;       // +0x48
    int bestComboIndex;        // +0x4C
    int pad50[15];             // +0x50..+0x8C
    unsigned int videoMemoryMiB; // +0x8C
};

// FUNCTION: 0x00866250
bool D3DGraphicsDriverManager::FindClosestDisplayResolution(D3DDeviceCombo* p, D3DDISPLAYMODE wanted, D3DDISPLAYMODE* out)
{
    D3DDISPLAYMODE best;
    ZeroMemory(&best, sizeof(best));
    std::vector<D3DDISPLAYMODE>* v = &p->unk64->modes;
    int bestDist = 100000;
    unsigned int count = v->size();
    unsigned int i = 0;
    if (count > 0) {
        do {
            D3DDISPLAYMODE* e = &(*v)[i];
            D3DDISPLAYMODE cur = *e;
            if (cur.Format == p->AdapterFormat) {
                int d = abs((int)cur.Width - (int)wanted.Width) + abs((int)cur.Height - (int)wanted.Height);
                if (d < bestDist) {
                    best = *e;
                    bestDist = d;
                    if (d == 0) break;
                }
            }
            ++i;
        } while (i < (unsigned int)count);
    }
    if (best.Width == 0) {
        *out = wanted;
        return false;
    }
    *out = best;
    return true;
}

}

