#include "CD3DEnumeration.h"
#include "D3DAdapterInfo.h"
#include "D3DDeviceCombo.h"
#include "D3DDeviceInfo.h"
#include "D3DDriver/D3DDisplaySettings.h"

// out of line in the exe (one folded body per element size)
template<> bool std::vector<D3DDISPLAYMODE>::empty() const;
template<> bool std::vector<D3DMULTISAMPLE_TYPE>::empty() const;
template<> bool std::vector<D3DDeviceCombo*>::empty() const;

// FUNCTION: 0x0086CCA0
void CD3DEnumeration::ResetPossiblePresentIntervalList()
{
    possiblePresentIntervals.FUN_005198D0(false);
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
void CD3DEnumeration::BuildPresentIntervalList(D3DDeviceInfo* pDeviceInfo, D3DDeviceCombo* pDeviceCombo)
{
    unsigned int count = possiblePresentIntervals.InlineSize();
    for (unsigned int i = 0; i < count; i++) {
        UINT pi = possiblePresentIntervals[i];
        if (*(BOOL*)&pDeviceCombo->Windowed) {
            if (pi == D3DPRESENT_INTERVAL_TWO || pi == D3DPRESENT_INTERVAL_THREE || pi == D3DPRESENT_INTERVAL_FOUR)
                continue;
        }
        if (pi != D3DPRESENT_INTERVAL_DEFAULT && !(pDeviceInfo->Caps.PresentationIntervals & pi))
            continue;
        pDeviceCombo->presentIntervalList.push_back(pi);
    }
}

// FUNCTION: 0x0086D2F0
void CD3DEnumeration::BuildDepthStencilFormatList(D3DDeviceCombo* combo)
{
    const unsigned count = possibleDepthStencilFormats.size();
    for (unsigned i = 0; i < count; ++i) {
        const D3DFORMAT format = *possibleDepthStencilFormats.GetOrDefault(i);
        if (FAILED(d3d->CheckDeviceFormat(combo->AdapterOrdinal, combo->DeviceType, combo->AdapterFormat,
                D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, format)))
            continue;
        if (SUCCEEDED(d3d->CheckDepthStencilMatch(combo->AdapterOrdinal, combo->DeviceType, combo->AdapterFormat,
                combo->BackBufferFormat, format)))
            combo->depthStencilFormatList.push_back(format);
    }
}

// FUNCTION: 0x0086D3A0
void CD3DEnumeration::BuildMultiSampleTypeList(D3DDeviceCombo* device_combo)
{
    unsigned int count = possibleMultisampleTypes.size();
    unsigned int i = 0;
    if (count > 0) {
        D3DDeviceCombo* combo = device_combo;
        D3DMULTISAMPLE_TYPE sampleType;
        DWORD quality;
        do {
            sampleType = possibleMultisampleTypes[i];
            HRESULT hr = d3d->CheckDeviceMultiSampleType(combo->AdapterOrdinal, combo->DeviceType,
                combo->BackBufferFormat, *(BOOL*)&combo->Windowed, sampleType, &quality);
            if (hr >= 0) {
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
void CD3DEnumeration::BuildDSMSConflictList(D3DDeviceCombo* device_combo)
{
    unsigned count = device_combo->depthStencilFormatList.size();
    for (unsigned i = 0; i < count; ++i) {
        D3DFORMAT fmt = *device_combo->depthStencilFormatList.GetOrDefault(i);
        unsigned msCount = device_combo->multiSampleTypeList.size();
        for (unsigned j = 0; j < msCount; ++j) {
            D3DMULTISAMPLE_TYPE ms = *device_combo->multiSampleTypeList.GetOrDefault(j);
            d3d->CheckDeviceMultiSampleType(device_combo->AdapterOrdinal, device_combo->DeviceType,
                fmt, *(BOOL*)&device_combo->Windowed, ms, NULL);
        }
    }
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
    // the exe's one body for this setter carries the address library's D3DDisplaySettings::SetFlags name
    ((D3DDriver::D3DDisplaySettings*)this)->SetFlags(1, 1, 1, 0);
}

// FUNCTION: 0x0086D710
int CD3DEnumeration::EnumerateDeviceCombos(D3DAdapterInfo* adapter_info, D3DDeviceInfo* device_info, ECBase::ECDynArray<D3DFORMAT>* adapter_format_list)
{
    __declspec(align(8)) D3DFORMAT backBufferFormats[] = {
        D3DFMT_A8R8G8B8, D3DFMT_X8R8G8B8, D3DFMT_A2R10G10B10,
        D3DFMT_R5G6B5, D3DFMT_A1R5G5B5, D3DFMT_X1R5G5B5
    };
    unsigned numFormats = adapter_format_list->InlineSize();
    for (unsigned formatIndex = 0; formatIndex < numFormats; ++formatIndex) {
        D3DFORMAT adapterFormat = (*adapter_format_list)[formatIndex];
        for (unsigned backBufferIndex = 0; backBufferIndex < 6; ++backBufferIndex) {
            D3DFORMAT backBufferFormat = backBufferFormats[backBufferIndex];
            for (int windowed = 0; windowed < 2; ++windowed) {
                if ((windowed != 0 || !adapter_info->displayModeList.empty()) &&
                    SUCCEEDED(d3d->CheckDeviceType(adapter_info->AdapterOrdinal, device_info->DevType, adapterFormat, backBufferFormat, windowed)) &&
                    (!requirePostPixelShaderBlending || SUCCEEDED(d3d->CheckDeviceFormat(adapter_info->AdapterOrdinal, device_info->DevType, adapterFormat, D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, D3DRTYPE_TEXTURE, backBufferFormat))) &&
                    (!confirmDevice || confirmDevice(d3d, &device_info->Caps, adapterFormat, backBufferFormat, windowed != 0))) {
                    D3DDeviceCombo* combo = new D3DDeviceCombo;
                    D3DDeviceCombo* value = combo;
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
                        ECBase::ECDynArray<D3DDeviceCombo*>& list = device_info->combos;
                        if (list.InlineSize() < list.capacity()) {
                            D3DDeviceCombo** last = list.RawLast();
                            *last = combo;
                            list.RawLastRef() = last + 1;
                        } else {
                            list.insert(list.end(), value);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0086DAF0
int CD3DEnumeration::EnumerateDevices(D3DAdapterInfo* pAdapterInfo, ECBase::ECDynArray<D3DFORMAT>* pAdapterFormatList)
{
    const D3DDEVTYPE devTypeArray[] = { D3DDEVTYPE_HAL, D3DDEVTYPE_SW, D3DDEVTYPE_REF };
    const unsigned int devTypeArrayCount = sizeof(devTypeArray) / sizeof(devTypeArray[0]);

    for (unsigned int idt = 0; idt < devTypeArrayCount; idt++) {
        D3DDeviceInfo* pDeviceInfo = new D3DDeviceInfo;
        // the pointer pushed from its own slot (std::vector<unsigned int>::push_back 0x0049D170, one folded body)
        D3DDeviceInfo* value = pDeviceInfo;
        if (pDeviceInfo == 0)
            return E_OUTOFMEMORY;
        pDeviceInfo->DevType = devTypeArray[idt];
        if (FAILED(d3d->GetDeviceCaps(pAdapterInfo->AdapterOrdinal, devTypeArray[idt], &pDeviceInfo->Caps))) {
            delete pDeviceInfo;
            continue;
        }
        if (FAILED(EnumerateDeviceCombos(pAdapterInfo, pDeviceInfo, pAdapterFormatList))) {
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
    ECBase::ECDynArray<D3DAdapterInfo*>* v = &adapterInfoList;
    unsigned count = v->size();
    unsigned i = 0;
    if (count > 0) {
        do {
            D3DAdapterInfo* d = (*v)[i];
            if (d != 0) {
                d->~D3DAdapterInfo();
                ::operator delete(d);
            }
            ++i;
        } while (i < count);
    }
    v->Clear(false);
}

// FUNCTION: 0x0086DEF0
CD3DEnumeration::~CD3DEnumeration()
{
    ClearAdapterInfoList();
}

// FUNCTION: 0x0086DF60
CD3DEnumeration* CD3DEnumeration::Get()
{
    static CD3DEnumeration s_instance;
    return &s_instance;
}
