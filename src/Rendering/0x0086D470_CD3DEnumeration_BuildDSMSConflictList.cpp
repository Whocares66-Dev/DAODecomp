#define CINTERFACE
#include <d3d9.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T& ElementAt(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (first && i < size()) return ElementAt(i);
        return s_default;
    }
};
}

struct D3DDeviceCombo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    BOOL isWindowed10;
    std::vector<D3DFORMAT> depthStencilFormatList;
    std::vector<D3DMULTISAMPLE_TYPE> multiSampleTypeList;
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
        D3DFORMAT fmt = device_combo->depthStencilFormatList[i];
        unsigned msCount = device_combo->multiSampleTypeList.size();
        for (unsigned j = 0; j < msCount; ++j) {
            D3DMULTISAMPLE_TYPE ms = device_combo->multiSampleTypeList[j];
            m_pD3D->lpVtbl->CheckDeviceMultiSampleType(
                m_pD3D, device_combo->AdapterOrdinal, device_combo->DeviceType,
                fmt, device_combo->isWindowed10, ms, NULL);
        }
    }
}
