#include "ECBase/ECDynArray.h"
#define CINTERFACE
#include <d3d9.h>

extern "C" void __cdecl _invalid_parameter_noinfo();


struct D3DDeviceCombo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    int isWindowed10;
    ECBase::ECDynArray<unsigned int> depthStencilFormatList;
};

class CD3DEnumeration {
public:
    IDirect3D9* m_pD3D;
    int unk4;
    ECBase::ECDynArray<D3DFORMAT> formats8;

    void BuildDepthStencilFormatList(D3DDeviceCombo* combo);
};

// FUNCTION: 0x0086D2F0
void CD3DEnumeration::BuildDepthStencilFormatList(D3DDeviceCombo* combo)
{
    const unsigned count = formats8.size();
    for (unsigned i = 0; i < count; ++i) {
        const unsigned int format = (*formats8.GetOrDefault(i));
        if (FAILED(m_pD3D->lpVtbl->CheckDeviceFormat(
                m_pD3D, combo->AdapterOrdinal, combo->DeviceType, combo->AdapterFormat,
                D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, static_cast<D3DFORMAT>(format))))
            continue;
        if (SUCCEEDED(m_pD3D->lpVtbl->CheckDepthStencilMatch(
                m_pD3D, combo->AdapterOrdinal, combo->DeviceType, combo->AdapterFormat,
                combo->BackBufferFormat, static_cast<D3DFORMAT>(format))))
            combo->depthStencilFormatList.push_back(format);
    }
}
