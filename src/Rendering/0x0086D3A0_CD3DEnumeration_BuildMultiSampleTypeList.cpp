extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    void _Tidy(bool built) throw();
    __declspec(noalias) void push_back(const T& v);
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (first && i < size()) return ElementAt(i); return s_default; }
    ~vector() { _Tidy(false); }
};
}

#define CINTERFACE
#include <d3d9.h>

struct D3DDeviceCombo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    BOOL isWindowed10;
    int pad14[4];
    std::vector<unsigned int> formats24;
    std::vector<DWORD> list34;
};

class CD3DEnumeration {
public:
    IDirect3D9* m_pD3D;
    int unk4;
    std::vector<D3DFORMAT> formats8;
    std::vector<D3DMULTISAMPLE_TYPE> list18;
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
