#include <windows.h>
#include <d3d9.h>
#include "Graphics/GraphicsDriverManager.h"
#include "ECBase/ECDynArray.h"

class D3DDeviceCombo { public: int unk0; D3DDEVTYPE devType; D3DFORMAT backFormat; D3DFORMAT unkC; int windowed; };
class D3DDeviceInfo;
class D3DAdapterInfo;
#include "Stub.h"
class CD3DEnumeration {
public:
    int unk0;
    bool (__stdcall *check)(IDirect3D9*, D3DCAPS9*, D3DFORMAT, D3DFORMAT, bool);
};
class D3DDeviceInfo { public: int pad0[0x4e]; ECBase::ECDynArray<D3DDeviceCombo*> combos; };
class D3DAdapterInfo { public: unsigned ordinal; int pad4[0x117]; ECBase::ECDynArray<D3DDeviceInfo*> devices; };
namespace D3DDriver {
class D3DGraphicsDriver;
struct CreationParameters { int data[18]; };
class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
    virtual CD3DEnumeration* GetEnumeration(bool);
    virtual bool ApplyCreationParameterDefaults(int*, int*, int*);
    virtual bool ModeSatisfiesRequest(D3DDeviceCombo*, int*, int*);
    virtual float ScoreModeAgainstRequest(D3DDeviceCombo*, int*, D3DDISPLAYMODE*);
    virtual void FitCreationParametersToMode(CreationParameters*, D3DDeviceCombo*, int*, int*, HWND);
    virtual IDirect3DDevice9* ResetDevice(HWND, CreationParameters*, D3DGraphicsDriver*, bool);
    virtual void FindClosestDisplayResolution();
    virtual bool FindBestCreationParameters(CreationParameters*, int*, int*, HWND, D3DGraphicsDriver*, bool);
    virtual ~D3DGraphicsDriverManager();
    virtual Graphics::GraphicsDriver* AcquireGraphicsDriver(HWND__*, unsigned int*, unsigned int*, unsigned char, bool, bool, unsigned char, bool, int, int);
    virtual void ReleaseDriver();
    virtual bool Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    virtual Graphics::ExternalDeviceCaps* BuildExternalDeviceCaps();
    virtual unsigned int vf24();
    bool initialized; CD3DEnumeration* enumeration; D3DGraphicsDriver* driver; int driverRefCount;
    int bestAdapterIndex, bestDeviceIndex, bestComboIndex;
};
// FUNCTION: 0x00865F20
bool D3DGraphicsDriverManager::FindBestCreationParameters(CreationParameters* output, int* request, int* options, HWND hwnd, D3DGraphicsDriver* device, bool test)
{
    CD3DEnumeration* en = GetEnumeration(false);
    int defaults[18];
    D3DCAPS9 caps;
    CreationParameters result;
    struct { CD3DEnumeration* enumeration; D3DDISPLAYMODE mode; } context;
    context.enumeration = en;
    IDirect3D9* d3d = (IDirect3D9*)direct3D9;
    ApplyCreationParameterDefaults(defaults, request, options);
    float bestScore = -1.0f;
    D3DDeviceCombo* best = 0;
    ECBase::ECDynArray<D3DAdapterInfo*>* adapters = (ECBase::ECDynArray<D3DAdapterInfo*>*)((Stub*)en)->GetAddress_0x5C();
    unsigned count = adapters->size();
    unsigned i = 0;
    if (i >= count) return false;
    do {
        D3DAdapterInfo* adapter = (*adapters)[i];
        d3d->GetAdapterDisplayMode(adapter->ordinal, &context.mode);
        unsigned j;
        unsigned dc = adapter->devices.size();
        j = 0;
        if (j < dc) do {
            D3DDeviceInfo* dev = adapter->devices[j];
            unsigned cc = dev->combos.size();
            unsigned k = 0;
            if (k < cc) do {
                D3DDeviceCombo* combo = dev->combos[k];
                if (!combo->windowed || combo->backFormat == context.mode.Format) {
                    d3d->GetDeviceCaps(i, combo->devType, &caps);
                    if (context.enumeration->check(d3d, &caps, combo->backFormat, combo->unkC, combo->windowed != 0) && ModeSatisfiesRequest(combo, request, options)) {
                        float score = ScoreModeAgainstRequest(combo, defaults, &context.mode);
                        if (score > bestScore) {
                            best = combo;
                            bestScore = score;
                            bestAdapterIndex = i;
                            bestDeviceIndex = j;
                            bestComboIndex = k;
                        }
                    }
                }
            } while (++k < cc);
        } while (++j < dc);
    } while (++i < count);
    if (best && best->devType == D3DDEVTYPE_HAL) {
        FitCreationParametersToMode(&result, best, request, options, hwnd);
        *output = result;
        if (device && test) return ResetDevice(hwnd, output, device, false) ? true : false;
        return true;
    }
    return false;
}
}
