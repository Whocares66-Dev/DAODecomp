#include "D3DDeviceCombo.h"
#include "CD3DEnumeration.h"
#include "D3DDeviceInfo.h"
#include "D3DAdapterInfo.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include <d3d9.h>
#include "Graphics/GraphicsDriverManager.h"
#include "ECBase/ECDynArray.h"

#include "Stub.h"
namespace D3DDriver {
class D3DGraphicsDriver;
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
        d3d->GetAdapterDisplayMode(adapter->AdapterOrdinal, &context.mode);
        unsigned j;
        unsigned dc = adapter->deviceInfoList.size();
        j = 0;
        if (j < dc) do {
            D3DDeviceInfo* dev = adapter->deviceInfoList[j];
            unsigned cc = dev->combos.size();
            unsigned k = 0;
            if (k < cc) do {
                D3DDeviceCombo* combo = dev->combos[k];
                if (!*(BOOL*)&combo->Windowed || combo->AdapterFormat == context.mode.Format) {
                    d3d->GetDeviceCaps(i, combo->DeviceType, &caps);
                    if (context.enumeration->confirmDevice(d3d, &caps, combo->AdapterFormat, combo->BackBufferFormat, *(BOOL*)&combo->Windowed != 0) && ModeSatisfiesRequest(combo, request, options)) {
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
    if (best && best->DeviceType == D3DDEVTYPE_HAL) {
        FitCreationParametersToMode(&result, best, request, options, hwnd);
        *output = result;
        if (device && test) return ResetDevice(hwnd, output, device, false) ? true : false;
        return true;
    }
    return false;
}
}
