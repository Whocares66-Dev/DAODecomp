#include "ECBase/ECDynArray.h"
#define CINTERFACE
#include <d3d9.h>
extern "C" void __cdecl _invalid_parameter_noinfo();


struct D3DDeviceCombo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    BOOL isWindowed10;
    ECBase::ECDynArray<D3DFORMAT> depthStencilFormatList;
    ECBase::ECDynArray<D3DMULTISAMPLE_TYPE> multiSampleTypeList;
};

class CD3DEnumeration {
public:
    IDirect3D9* m_pD3D;
    void BuildDSMSConflictList(D3DDeviceCombo* device_combo);
};

// FUNCTION: 0x0086D470
void CD3DEnumeration::BuildDSMSConflictList(D3DDeviceCombo* device_combo)
{
    unsigned count = device_combo->depthStencilFormatList.size();
    for (unsigned i = 0; i < count; ++i) {
        D3DFORMAT fmt = (*device_combo->depthStencilFormatList.GetOrDefault(i));
        unsigned msCount = device_combo->multiSampleTypeList.size();
        for (unsigned j = 0; j < msCount; ++j) {
            D3DMULTISAMPLE_TYPE ms = (*device_combo->multiSampleTypeList.GetOrDefault(j));
            m_pD3D->lpVtbl->CheckDeviceMultiSampleType(
                m_pD3D, device_combo->AdapterOrdinal, device_combo->DeviceType,
                fmt, device_combo->isWindowed10, ms, NULL);
        }
    }
}
