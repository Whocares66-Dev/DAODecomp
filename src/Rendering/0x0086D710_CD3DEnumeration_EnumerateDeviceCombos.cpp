#include <d3d9.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first; T* last; T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    unsigned capacity() const { return first == 0 ? 0 : (unsigned)(end - first); }
    T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
    T& operator[](unsigned i) { if (i < size()) return ElementAt(i); return s_default; }
    void _Tidy() throw();
    bool empty() const;
    void insert(void* outIter, void* container, void* where, void* value);
    ~vector() { _Tidy(); }
};
}
struct D3DDeviceInfo;
struct D3DAdapterInfo {
    UINT AdapterOrdinal;
    int pad4[(0x450 - 4)/4];
    std::vector<D3DDISPLAYMODE> displayModeList;
};
struct D3DDeviceInfo {
    int unk0;
    D3DDEVTYPE DevType;
    D3DCAPS9 Caps;
    std::vector<unsigned int> deviceComboList;
};
struct D3DDeviceCombo {
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    volatile BOOL Windowed;
    std::vector<void*> depthStencilFormatList;
    std::vector<void*> multiSampleTypeList;
    std::vector<void*> multiSampleQualityList;
    std::vector<void*> presentIntervalList;
    std::vector<void*> dsmsConflictList;
    D3DAdapterInfo* adapterInfo;
    D3DDeviceInfo* volatile deviceInfo;
    D3DDeviceCombo();
};
class CD3DEnumeration {
public:
    IDirect3D9* m_pD3D;
    bool (__stdcall* check)(IDirect3D9*, const D3DCAPS9*, D3DFORMAT, D3DFORMAT, bool);
    int pad8[(0x38-8)/4];
    unsigned char unk38;
    int EnumerateDeviceCombos(D3DAdapterInfo*, D3DDeviceInfo*, std::vector<D3DFORMAT>*);
    void BuildDepthStencilFormatList(D3DDeviceCombo*);
    void BuildMultiSampleTypeList(D3DDeviceCombo*);
    void BuildDSMSConflictList(D3DDeviceCombo*);
    void BuildPresentIntervalList(D3DDeviceInfo*, D3DDeviceCombo*);
};
// FUNCTION: 0x0086D710
int CD3DEnumeration::EnumerateDeviceCombos(D3DAdapterInfo* adapter_info, D3DDeviceInfo* device_info, std::vector<D3DFORMAT>* adapter_format_list)
{
    __declspec(align(8)) D3DFORMAT backBufferFormats[] = {
        D3DFMT_A8R8G8B8, D3DFMT_X8R8G8B8, D3DFMT_A2R10G10B10,
        D3DFMT_R5G6B5, D3DFMT_A1R5G5B5, D3DFMT_X1R5G5B5
    };
    unsigned numFormats = adapter_format_list->size();
    for (unsigned formatIndex = 0; formatIndex < numFormats; ++formatIndex) {
        D3DFORMAT adapterFormat = (*adapter_format_list)[formatIndex];
        for (unsigned backBufferIndex = 0; backBufferIndex < 6; ++backBufferIndex) {
            D3DFORMAT backBufferFormat = backBufferFormats[backBufferIndex];
            for (int windowed = 0; windowed < 2; ++windowed) {
                if ((windowed != 0 || !adapter_info->displayModeList.empty()) &&
                    SUCCEEDED(m_pD3D->CheckDeviceType(adapter_info->AdapterOrdinal, device_info->DevType, adapterFormat, backBufferFormat, windowed)) &&
                    (!unk38 || SUCCEEDED(m_pD3D->CheckDeviceFormat(adapter_info->AdapterOrdinal, device_info->DevType, adapterFormat, D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, D3DRTYPE_TEXTURE, backBufferFormat))) &&
                    (!check || check(m_pD3D, &device_info->Caps, adapterFormat, backBufferFormat, windowed != 0))) {
                    D3DDeviceCombo* combo = new D3DDeviceCombo;
                    {
                    unsigned value = (unsigned)combo;
                    if (!combo) return E_OUTOFMEMORY;
                    combo->AdapterOrdinal = adapter_info->AdapterOrdinal;
                    combo->DeviceType = device_info->DevType;
                    combo->AdapterFormat = adapterFormat;
                    combo->BackBufferFormat = backBufferFormat;
                    combo->Windowed = (windowed != 0);
                    BuildDepthStencilFormatList(combo);
                    BuildMultiSampleTypeList(combo);
                    if (combo->multiSampleTypeList.empty()) {
                        delete combo;
                    } else {
                        BuildDSMSConflictList(combo);
                        BuildPresentIntervalList(device_info, combo);
                        combo->adapterInfo = adapter_info;
                        combo->deviceInfo = device_info;
                        std::vector<unsigned int>& list = device_info->deviceComboList;
                        if (list.size() < list.capacity()) {
                            unsigned* p = list.last;
                            *p = (unsigned)combo;
                            list.last = p + 1;
                        } else {
                            unsigned* where = list.last;
                            if (list.first > where) _invalid_parameter_noinfo();
                            unsigned outIter[2];
                            list.insert(outIter, &list, where, &value);
                        }
                    }
                    }
                }
            }
        }
    }
    return 0;
}
