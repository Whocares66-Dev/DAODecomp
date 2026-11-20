#include <windows.h>
#include <d3d9.h>

namespace std {
template<class T> struct vector {
    T* first; T* last; T* end;
    vector(unsigned int count);
    void _Tidy(bool built) throw();
    void push_back(const T& v);
    bool empty();
    ~vector() { _Tidy(false); }
};
}

class D3DDeviceInfo {
public:
    int unk0;
    D3DDEVTYPE DevType;
    D3DCAPS9 Caps;
    std::vector<void*> list138;
    int tail144;
    D3DDeviceInfo() : list138(0) {}
    ~D3DDeviceInfo();
};

class D3DAdapterInfo {
public:
    unsigned int AdapterOrdinal;
    char pad4[0x460 - 4];
    std::vector<unsigned int> list460;
};

class CD3DEnumeration {
public:
    IDirect3D9* m_pD3D;
    int EnumerateDeviceCombos(D3DAdapterInfo* pAdapterInfo, D3DDeviceInfo* pDeviceInfo, void* pAdapterFormatList);
    int EnumerateDevices(D3DAdapterInfo* pAdapterInfo, void* pAdapterFormatList);
};

// FUNCTION: 0x0086DAF0
int CD3DEnumeration::EnumerateDevices(D3DAdapterInfo* pAdapterInfo, void* pAdapterFormatList)
{
    const D3DDEVTYPE devTypeArray[] = { D3DDEVTYPE_HAL, D3DDEVTYPE_SW, D3DDEVTYPE_REF };
    const unsigned int devTypeArrayCount = sizeof(devTypeArray) / sizeof(devTypeArray[0]);

    for (unsigned int idt = 0; idt < devTypeArrayCount; idt++) {
        D3DDeviceInfo* pDeviceInfo = new D3DDeviceInfo;
        {
        unsigned int p = (unsigned int)pDeviceInfo;
        if (pDeviceInfo == 0)
            return E_OUTOFMEMORY;
        pDeviceInfo->DevType = devTypeArray[idt];
        if (FAILED(m_pD3D->GetDeviceCaps(pAdapterInfo->AdapterOrdinal, devTypeArray[idt], &pDeviceInfo->Caps))) {
            pDeviceInfo->~D3DDeviceInfo();
            ::operator delete(pDeviceInfo);
            continue;
        }
        if (FAILED(EnumerateDeviceCombos(pAdapterInfo, pDeviceInfo, pAdapterFormatList))) {
            pDeviceInfo->~D3DDeviceInfo();
            ::operator delete(pDeviceInfo);
            continue;
        }
        if (!pDeviceInfo->list138.empty()) {
            pAdapterInfo->list460.push_back(p);
        }
        }
    }
    return 0;
}
