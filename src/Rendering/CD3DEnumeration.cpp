// The original translation unit of the object 0x0086CCA0..0x0086DFD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "CD3DEnumeration.h"
#include "D3DAdapterInfo.h"
#include "D3DDeviceCombo.h"
#include "D3DDeviceInfo.h"
#include "D3DDriver/D3DDisplaySettings.h"
#include "ECBase/ECDynArrayOps.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<D3DDSMSConflict> &v, unsigned int n)
{
    D3DDSMSConflict tmp;
    v.resize(n, tmp);
}

template <> inline void ECDynArrayResize(std::vector<D3DFORMAT> &v, unsigned int n, const void *)
{
    v.resize(n, (D3DFORMAT)0);
}

template <> inline void ECDynArrayResize(std::vector<D3DMULTISAMPLE_TYPE> &v, unsigned int n, const void *)
{
    v.resize(n, (D3DMULTISAMPLE_TYPE)0);
}
} // namespace ECBase

// out of line in the exe (one folded body per element size)
template __declspec(noinline) bool std::vector<D3DDISPLAYMODE>::empty() const;

template __declspec(noinline) bool std::vector<D3DMULTISAMPLE_TYPE>::empty() const;

template __declspec(noinline) bool std::vector<D3DDeviceCombo *>::empty() const;

template __declspec(noinline) bool std::vector<D3DDeviceInfo *>::empty() const;

// the local format list's destructor is inline here, its vector's _Tidy out of
// line (0x0046C760, one folded body)

// the display-mode order EnumerateAdapters sorts by (std::_Med3 0x0086BF10):
// wider, then taller, then the higher format, then the higher refresh rate
// first (3-way compare wrapped for std::sort, from DXUT's SortModesCallback)
struct DisplayModeLess
{
    static __forceinline int Compare(const D3DDISPLAYMODE &a, const D3DDISPLAYMODE &b)
    {
        if (a.Width > b.Width)
            return 1;
        if (a.Width < b.Width)
            return -1;
        if (a.Height > b.Height)
            return 1;
        if (a.Height < b.Height)
            return -1;
        if (a.Format > b.Format)
            return 1;
        if (a.Format < b.Format)
            return -1;
        if (a.RefreshRate > b.RefreshRate)
            return 1;
        if (a.RefreshRate < b.RefreshRate)
            return -1;
        return 0;
    }

    __forceinline bool operator()(const D3DDISPLAYMODE &a, const D3DDISPLAYMODE &b) const
    {
        return Compare(a, b) > 0;
    }
};

// FUNCTION: 0x0086CCA0
void CD3DEnumeration::ResetPossiblePresentIntervalList()
{
    possiblePresentIntervals.Clear(false);
    UINT v;
    v = D3DPRESENT_INTERVAL_IMMEDIATE;
    possiblePresentIntervals.push_back(v);
    v = D3DPRESENT_INTERVAL_DEFAULT;
    possiblePresentIntervals.push_back(v);
    v = D3DPRESENT_INTERVAL_ONE;
    possiblePresentIntervals.push_back(v);
    v = D3DPRESENT_INTERVAL_TWO;
    possiblePresentIntervals.push_back(v);
    v = D3DPRESENT_INTERVAL_THREE;
    possiblePresentIntervals.push_back(v);
    v = D3DPRESENT_INTERVAL_FOUR;
    possiblePresentIntervals.push_back(v);
}

// FUNCTION: 0x0086CD30
void CD3DEnumeration::BuildPresentIntervalList(D3DDeviceInfo *pDeviceInfo, D3DDeviceCombo *pDeviceCombo)
{
    unsigned int count = possiblePresentIntervals.InlineSize();
    for (unsigned int i = 0; i < count; i++)
    {
        UINT pi = possiblePresentIntervals[i];
        if (*(BOOL *)&pDeviceCombo->Windowed)
        {
            if (pi == D3DPRESENT_INTERVAL_TWO || pi == D3DPRESENT_INTERVAL_THREE || pi == D3DPRESENT_INTERVAL_FOUR)
                continue;
        }
        if (pi != D3DPRESENT_INTERVAL_DEFAULT && !(pDeviceInfo->Caps.PresentationIntervals & pi))
            continue;
        pDeviceCombo->presentIntervalList.push_back(pi);
    }
}

// FUNCTION: 0x0086D060
D3DDeviceCombo::D3DDeviceCombo()
    : depthStencilFormatList(0), multiSampleTypeList(0), multiSampleQualityList(0), presentIntervalList(0),
      dsmsConflictList(0)
{
}

// FUNCTION: 0x0086D0F0
void CD3DEnumeration::ResetPossibleDepthStencilFormats()
{
    possibleDepthStencilFormats.Clear(false);
    D3DFORMAT v;
    v = D3DFMT_D16;
    possibleDepthStencilFormats.push_back(v);
    v = D3DFMT_D15S1;
    possibleDepthStencilFormats.push_back(v);
    v = D3DFMT_D24X8;
    possibleDepthStencilFormats.push_back(v);
    v = D3DFMT_D24S8;
    possibleDepthStencilFormats.push_back(v);
    v = D3DFMT_D24X4S4;
    possibleDepthStencilFormats.push_back(v);
    v = D3DFMT_D32;
    possibleDepthStencilFormats.push_back(v);
}

// FUNCTION: 0x0086D180
void CD3DEnumeration::ResetPossibleMultisampleTypeList()
{
    possibleMultisampleTypes.Clear(false);
    D3DMULTISAMPLE_TYPE v;
    v = (D3DMULTISAMPLE_TYPE)0;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)1;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)2;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)3;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)4;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)5;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)6;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)7;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)8;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)9;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)10;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)11;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)12;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)13;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)14;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)15;
    possibleMultisampleTypes.push_back(v);
    v = (D3DMULTISAMPLE_TYPE)16;
    possibleMultisampleTypes.push_back(v);
}

// FUNCTION: 0x0086D2F0
void CD3DEnumeration::BuildDepthStencilFormatList(D3DDeviceCombo *combo)
{
    const unsigned count = possibleDepthStencilFormats.size();
    for (unsigned i = 0; i < count; ++i)
    {
        const D3DFORMAT format = possibleDepthStencilFormats[i];
        if (FAILED(d3d->CheckDeviceFormat(combo->AdapterOrdinal, combo->DeviceType, combo->AdapterFormat,
                                          D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, format)))
            continue;
        if (SUCCEEDED(d3d->CheckDepthStencilMatch(combo->AdapterOrdinal, combo->DeviceType, combo->AdapterFormat,
                                                  combo->BackBufferFormat, format)))
            combo->depthStencilFormatList.push_back(format);
    }
}

// FUNCTION: 0x0086D3A0
void CD3DEnumeration::BuildMultiSampleTypeList(D3DDeviceCombo *device_combo)
{
    unsigned int count = possibleMultisampleTypes.size();
    unsigned int i = 0;
    if (count > 0)
    {
        D3DDeviceCombo *combo = device_combo;
        D3DMULTISAMPLE_TYPE sampleType;
        DWORD quality;
        do
        {
            sampleType = possibleMultisampleTypes[i];
            HRESULT hr =
                d3d->CheckDeviceMultiSampleType(combo->AdapterOrdinal, combo->DeviceType, combo->BackBufferFormat,
                                                *(BOOL *)&combo->Windowed, sampleType, &quality);
            if (hr >= 0)
            {
                combo->multiSampleTypeList.push_back(sampleType);
                DWORD maxQuality = multisampleQualityMax + 1;
                if (quality > maxQuality)
                    quality = maxQuality;
                DWORD cappedQuality = quality;
                combo->multiSampleQualityList.push_back(cappedQuality);
            }
            i++;
        } while (i < count);
    }
}

// FUNCTION: 0x0086D470
void CD3DEnumeration::BuildDSMSConflictList(D3DDeviceCombo *device_combo)
{
    unsigned count = device_combo->depthStencilFormatList.size();
    for (unsigned i = 0; i < count; ++i)
    {
        D3DFORMAT fmt = device_combo->depthStencilFormatList[i];
        unsigned msCount = device_combo->multiSampleTypeList.size();
        for (unsigned j = 0; j < msCount; ++j)
        {
            D3DMULTISAMPLE_TYPE ms = device_combo->multiSampleTypeList[j];
            d3d->CheckDeviceMultiSampleType(device_combo->AdapterOrdinal, device_combo->DeviceType, fmt,
                                            *(BOOL *)&device_combo->Windowed, ms, NULL);
        }
    }
}

// FUNCTION: 0x0086D560
D3DDeviceInfo::~D3DDeviceInfo()
{
    unsigned int count = combos.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        D3DDeviceCombo *p = combos[i];
        delete p;
    }
    combos.Clear(false);
}

// FUNCTION: 0x0086D630
CD3DEnumeration::CD3DEnumeration()
{
    d3d = 0;
    confirmDevice = 0;
    requirePostPixelShaderBlending = true;
    minWidth = 800;
    minHeight = 600;
    maxWidth = (UINT)-1;
    maxHeight = (UINT)-1;
    refreshMin = 0;
    refreshMax = (UINT)-1;
    multisampleQualityMax = 0xffff;
    ResetPossibleDepthStencilFormats();
    ResetPossibleMultisampleTypeList();
    ResetPossiblePresentIntervalList();
    // the exe's one body for this setter carries the address library's
    // D3DDisplaySettings::SetFlags name
    ((D3DDriver::D3DDisplaySettings *)this)->SetFlags(1, 1, 1, 0);
}

// FUNCTION: 0x0086D710
int CD3DEnumeration::EnumerateDeviceCombos(D3DAdapterInfo *adapter_info, D3DDeviceInfo *device_info,
                                           ECBase::ECDynArray<D3DFORMAT> *adapter_format_list)
{
    __declspec(align(8)) D3DFORMAT backBufferFormats[] = {D3DFMT_A8R8G8B8, D3DFMT_X8R8G8B8, D3DFMT_A2R10G10B10,
                                                          D3DFMT_R5G6B5,   D3DFMT_A1R5G5B5, D3DFMT_X1R5G5B5};
    unsigned numFormats = adapter_format_list->InlineSize();
    for (unsigned formatIndex = 0; formatIndex < numFormats; ++formatIndex)
    {
        D3DFORMAT adapterFormat = (*adapter_format_list)[formatIndex];
        for (unsigned backBufferIndex = 0; backBufferIndex < 6; ++backBufferIndex)
        {
            D3DFORMAT backBufferFormat = backBufferFormats[backBufferIndex];
            for (int windowed = 0; windowed < 2; ++windowed)
            {
                if ((windowed != 0 || !adapter_info->displayModeList.empty()) &&
                    SUCCEEDED(d3d->CheckDeviceType(adapter_info->AdapterOrdinal, device_info->DevType, adapterFormat,
                                                   backBufferFormat, windowed)) &&
                    (!requirePostPixelShaderBlending ||
                     SUCCEEDED(d3d->CheckDeviceFormat(adapter_info->AdapterOrdinal, device_info->DevType, adapterFormat,
                                                      D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, D3DRTYPE_TEXTURE,
                                                      backBufferFormat))) &&
                    (!confirmDevice ||
                     confirmDevice(d3d, &device_info->Caps, adapterFormat, backBufferFormat, windowed != 0)))
                {
                    D3DDeviceCombo *combo = new D3DDeviceCombo;
                    D3DDeviceCombo *value = combo;
                    if (!combo)
                        return E_OUTOFMEMORY;
                    combo->AdapterOrdinal = adapter_info->AdapterOrdinal;
                    combo->DeviceType = device_info->DevType;
                    combo->AdapterFormat = adapterFormat;
                    combo->BackBufferFormat = backBufferFormat;
                    combo->Windowed = (windowed != 0);
                    BuildDepthStencilFormatList(combo);
                    BuildMultiSampleTypeList(combo);
                    if (combo->multiSampleTypeList.empty())
                    {
                        delete combo;
                    }
                    else
                    {
                        BuildDSMSConflictList(combo);
                        BuildPresentIntervalList(device_info, combo);
                        combo->adapterInfo = adapter_info;
                        combo->deviceInfo = device_info;
                        ECBase::ECDynArray<D3DDeviceCombo *> &list = device_info->combos;
                        if (list.InlineSize() < list.capacity())
                        {
                            D3DDeviceCombo **last = list.RawLast();
                            *last = combo;
                            list.RawLastRef() = last + 1;
                        }
                        else
                        {
                            list.insert(list.end(), value);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0086DA10
D3DAdapterInfo::~D3DAdapterInfo()
{
    displayModeList.Clear(false);
    ECBase::ECDynArray<D3DDeviceInfo *> *v = &deviceInfoList;
    unsigned count;
    if (v->RawFirst() == 0)
        count = 0;
    else
        count = (unsigned)(v->RawLast() - v->RawFirst());
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            D3DDeviceInfo *d = (*v)[i];
            delete d;
            ++i;
        } while (i < count);
    }
    deviceInfoList.Clear(false);
}

// FUNCTION: 0x0086DAF0
int CD3DEnumeration::EnumerateDevices(D3DAdapterInfo *pAdapterInfo, ECBase::ECDynArray<D3DFORMAT> *pAdapterFormatList)
{
    const D3DDEVTYPE devTypeArray[] = {D3DDEVTYPE_HAL, D3DDEVTYPE_SW, D3DDEVTYPE_REF};
    const unsigned int devTypeArrayCount = sizeof(devTypeArray) / sizeof(devTypeArray[0]);

    for (unsigned int idt = 0; idt < devTypeArrayCount; idt++)
    {
        D3DDeviceInfo *pDeviceInfo = new D3DDeviceInfo;
        // the pointer pushed from its own slot (std::vector<unsigned
        // int>::push_back 0x0049D170, one folded body)
        D3DDeviceInfo *value = pDeviceInfo;
        if (pDeviceInfo == 0)
            return E_OUTOFMEMORY;
        pDeviceInfo->DevType = devTypeArray[idt];
        if (FAILED(d3d->GetDeviceCaps(pAdapterInfo->AdapterOrdinal, devTypeArray[idt], &pDeviceInfo->Caps)))
        {
            delete pDeviceInfo;
            continue;
        }
        if (FAILED(EnumerateDeviceCombos(pAdapterInfo, pDeviceInfo, pAdapterFormatList)))
        {
            delete pDeviceInfo;
            continue;
        }
        if (!pDeviceInfo->combos.empty())
            pAdapterInfo->deviceInfoList.push_back(value);
    }
    return 0;
}

// FUNCTION: 0x0086DC10
void CD3DEnumeration::ClearAdapterInfoList()
{
    ECBase::ECDynArray<D3DAdapterInfo *> *v = &adapterInfoList;
    unsigned count = v->size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            D3DAdapterInfo *d = (*v)[i];
            if (d != 0)
            {
                d->~D3DAdapterInfo();
                ::operator delete(d);
            }
            ++i;
        } while (i < count);
    }
    v->Clear(false);
}

// FUNCTION: 0x0086DC80
int CD3DEnumeration::EnumerateAdapters(IDirect3D9 *pD3D, bool(__stdcall *pConfirmDevice)(IDirect3D9 *, D3DCAPS9 *,
                                                                                         D3DFORMAT, D3DFORMAT, bool))
{
    d3d = pD3D;
    confirmDevice = pConfirmDevice;
    ClearAdapterInfoList();
    ECBase::ECDynArray<D3DFORMAT> adapterFormatList(0);
    unsigned int numAdapters = pD3D->GetAdapterCount();
    for (unsigned int adapterOrdinal = 0; adapterOrdinal < numAdapters; ++adapterOrdinal)
    {
        D3DAdapterInfo *pAdapterInfo = new D3DAdapterInfo;
        D3DAdapterInfo *value = pAdapterInfo;
        if (pAdapterInfo == 0)
            return E_OUTOFMEMORY;
        pAdapterInfo->AdapterOrdinal = adapterOrdinal;
        pD3D->GetAdapterIdentifier(adapterOrdinal, 0, &pAdapterInfo->AdapterIdentifier);
        adapterFormatList.Clear(false);
        unsigned int numModes = pD3D->GetAdapterModeCount(adapterOrdinal, D3DFMT_X8R8G8B8);
        for (unsigned int mode = 0; mode < numModes; ++mode)
        {
            D3DDISPLAYMODE displayMode;
            pD3D->EnumAdapterModes(adapterOrdinal, D3DFMT_X8R8G8B8, mode, &displayMode);
            if (displayMode.Width >= minWidth && displayMode.Height >= minHeight && displayMode.Width <= maxWidth &&
                displayMode.Height <= maxHeight && displayMode.RefreshRate >= refreshMin &&
                displayMode.RefreshRate <= refreshMax)
            {
                pAdapterInfo->displayModeList.push_back(displayMode);
                if (adapterFormatList.IndexOf(displayMode.Format) == -1)
                    adapterFormatList.push_back(displayMode.Format);
            }
        }
        D3DDISPLAYMODE adapterDesktopDisplayMode;
        pD3D->GetAdapterDisplayMode(adapterOrdinal, &adapterDesktopDisplayMode);
        if (adapterFormatList.IndexOf(adapterDesktopDisplayMode.Format) == -1)
            adapterFormatList.push_back(adapterDesktopDisplayMode.Format);
        ECBase::ECDynArray<D3DDISPLAYMODE> &modes = pAdapterInfo->displayModeList;
        std::sort(modes.begin(), modes.end(), DisplayModeLess());
        if (SUCCEEDED(EnumerateDevices(pAdapterInfo, &adapterFormatList)))
        {
            if (!pAdapterInfo->deviceInfoList.empty())
                adapterInfoList.push_back(value);
            else
                delete pAdapterInfo;
        }
        else
            delete pAdapterInfo;
    }
    return 0;
}

// FUNCTION: 0x0086DEF0
CD3DEnumeration::~CD3DEnumeration()
{
    ClearAdapterInfoList();
}

// FUNCTION: 0x0086DF60
CD3DEnumeration *CD3DEnumeration::Get()
{
    static CD3DEnumeration s_instance;
    return &s_instance;
}

// folded in the exe with Stub::GetAddress_0x5C (0x0054F890)
ECBase::ECDynArray<D3DAdapterInfo *> *CD3DEnumeration::GetAdapterInfoList()
{
    return &adapterInfoList;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
