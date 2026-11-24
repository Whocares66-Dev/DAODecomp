
namespace std {
}

#define CINTERFACE
#include <d3d9.h>
#include "ECBase/ECDynArray.h"

struct D3DDeviceCombo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    BOOL isWindowed10;
    int pad14[4];
    ECBase::ECDynArray<unsigned int> formats24;
    ECBase::ECDynArray<DWORD> list34;
};

class CD3DEnumeration {
public:
    IDirect3D9* m_pD3D;
    int unk4;
    ECBase::ECDynArray<D3DFORMAT> formats8;
    ECBase::ECDynArray<D3DMULTISAMPLE_TYPE> list18;
    int pad28[(0x58 - 0x28) / 4];
    int unk58;
    void BuildMultiSampleTypeList(D3DDeviceCombo* device_combo);
};

// FUNCTION: 0x0086D3A0
void CD3DEnumeration::BuildMultiSampleTypeList(D3DDeviceCombo* device_combo)
{
    unsigned int count = list18.size();
    unsigned int i = 0;
    if (count > 0) {
        D3DDeviceCombo* combo = device_combo;
        unsigned int sampleType;
        DWORD quality;
        do {
            sampleType = list18[i];
            int hr = m_pD3D->lpVtbl->CheckDeviceMultiSampleType(
                m_pD3D, combo->AdapterOrdinal, combo->DeviceType,
                combo->BackBufferFormat, combo->isWindowed10,
                (D3DMULTISAMPLE_TYPE)sampleType, &quality);
            if (hr >= 0) {
                combo->formats24.push_back(sampleType);
                unsigned int maxQuality = unk58 + 1;
                if (quality > maxQuality)
                    quality = maxQuality;
                DWORD cappedQuality = quality;
                combo->list34.push_back(cappedQuality);
            }
            i++;
        } while (i < count);
    }
}
