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
    __declspec(noalias) void push_back(const T& value);

    __forceinline unsigned size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }

    __forceinline T& ElementAt(unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& operator[](unsigned i) {
        if (first && i < size())
            return ElementAt(i);
        return s_default;
    }
};
}

struct D3DDeviceCombo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    int isWindowed10;
    std::vector<unsigned int> depthStencilFormatList;
};

class CD3DEnumeration {
public:
    IDirect3D9* m_pD3D;
    int unk4;
    std::vector<D3DFORMAT> formats8;

    void BuildDepthStencilFormatList(D3DDeviceCombo* combo);
};

// FUNCTION: 0x0086D2F0
void CD3DEnumeration::BuildDepthStencilFormatList(D3DDeviceCombo* combo)
{
    const unsigned count = formats8.size();
    for (unsigned i = 0; i < count; ++i) {
        const unsigned int format = formats8[i];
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
