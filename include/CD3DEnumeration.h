#pragma once
// Drafted by tools/gen_headers.py for CD3DEnumeration: verify and fix; every line is from what matched files prove.
// sizeof 0x6C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <vector>
#include <stddef.h>
class D3DAdapterInfo; class D3DDeviceCombo; class D3DDeviceInfo; class D3DFORMAT; class IDirect3D9;

class CD3DEnumeration {
public:
    void BuildDSMSConflictList(D3DDeviceCombo* device_combo);  // 0x0086D470
    void BuildDepthStencilFormatList(D3DDeviceCombo* combo);  // 0x0086D2F0
    void BuildMultiSampleTypeList(D3DDeviceCombo* device_combo);  // 0x0086D3A0
    void BuildPresentIntervalList(D3DDeviceInfo* pDeviceInfo, D3DDeviceCombo* pDeviceCombo);  // 0x0086CD30
    CD3DEnumeration();  // 0x0086D630
    void ClearAdapterInfoList();  // 0x0086DC10
    int EnumerateAdapters(IDirect3D9* d3d, unsigned int p2);  // 0x0086DC80
    int EnumerateDeviceCombos(D3DAdapterInfo* adapter_info, D3DDeviceInfo* device_info, std::vector<D3DFORMAT>* adapter_format_list);  // 0x0086D710
    int EnumerateDevices(D3DAdapterInfo* pAdapterInfo, void* pAdapterFormatList);  // 0x0086DAF0
    static CD3DEnumeration* Get();  // 0x0086DF60
    void ResetPossibleDepthStencilFormats();  // 0x0086D0F0
    void ResetPossibleMultisampleTypeList();  // 0x0086D180
    void ResetPossiblePresentIntervalList();  // 0x0086CCA0
    ~CD3DEnumeration();  // 0x0086DEF0

    char pad_0000[0x6C];  // +0x0 to the end, nothing proves a field
};
typedef char CD3DEnumeration_size[sizeof(CD3DEnumeration) == 0x6C ? 1 : -1];
