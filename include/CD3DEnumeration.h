#pragma once
// sizeof 0x6C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include <d3d9.h> // D3DFORMAT is the d3d9types.h enum, IDirect3D9 the SDK interface
#include "ECBase/ECDynArray.h"
class D3DAdapterInfo;
class D3DDeviceCombo;
class D3DDeviceInfo;

class CD3DEnumeration
{
  public:
    void ResetPossiblePresentIntervalList(); // 0x0086CCA0
    void SetFlags(bool software, bool hardware, bool pureHardware, bool mixed); // 0x0086BCC0
    void BuildPresentIntervalList(D3DDeviceInfo *pDeviceInfo,
                                  D3DDeviceCombo *pDeviceCombo); // 0x0086CD30
    void ResetPossibleDepthStencilFormats();                     // 0x0086D0F0
    void ResetPossibleMultisampleTypeList();                     // 0x0086D180
    void BuildDepthStencilFormatList(D3DDeviceCombo *combo);     // 0x0086D2F0
    void BuildMultiSampleTypeList(D3DDeviceCombo *device_combo); // 0x0086D3A0
    void BuildDSMSConflictList(D3DDeviceCombo *device_combo);    // 0x0086D470
    CD3DEnumeration();                                           // 0x0086D630
    int EnumerateDeviceCombos(D3DAdapterInfo *adapter_info, D3DDeviceInfo *device_info,
                              ECBase::ECDynArray<D3DFORMAT> *adapter_format_list); // 0x0086D710
    int EnumerateDevices(D3DAdapterInfo *pAdapterInfo,
                         ECBase::ECDynArray<D3DFORMAT> *pAdapterFormatList); // 0x0086DAF0
    ECBase::ECDynArray<D3DAdapterInfo *> *GetAdapterInfoList();              // 0x0054F890 (folded field accessor)
    void ClearAdapterInfoList();                                             // 0x0086DC10
    int EnumerateAdapters(IDirect3D9 *d3d,
                          bool(__stdcall *confirmDevice)(IDirect3D9 *, D3DCAPS9 *, D3DFORMAT, D3DFORMAT,
                                                         bool)); // 0x0086DC80
    ~CD3DEnumeration();                                          // 0x0086DEF0
    static CD3DEnumeration *Get();                               // 0x0086DF60

    IDirect3D9 *d3d; // +0x0: EnumerateAdapters stores its first argument (0x0086DCB1)
    // +0x4: EnumerateAdapters stores its second argument (0x0086DCB4);
    // GetEnumeration 0x00865B00 passes D3DDriver::IsShaderModel2Capable
    // 0x008655B0 (ret 0x14), FindBestCreationParameters 0x00865F20 calls it with
    // (d3d, caps, adapter format, back buffer format, windowed)
    bool(__stdcall *confirmDevice)(IDirect3D9 *d3d, D3DCAPS9 *caps, D3DFORMAT adapterFormat, D3DFORMAT backBufferFormat,
                                   bool windowed);
    ECBase::ECDynArray<D3DFORMAT> possibleDepthStencilFormats;        // +0x8: ResetPossibleDepthStencilFormats,
                                                                      // BuildDepthStencilFormatList
    ECBase::ECDynArray<D3DMULTISAMPLE_TYPE> possibleMultisampleTypes; // +0x18: ResetPossibleMultisampleTypeList,
                                                                      // BuildMultiSampleTypeList
    ECBase::ECDynArray<UINT> possiblePresentIntervals;                // +0x28: ResetPossiblePresentIntervalList,
                                                                      // BuildPresentIntervalList
    bool requirePostPixelShaderBlending;                              // +0x38: the constructor sets 1;
                                                                      // EnumerateDeviceCombos tests it
                                                                      // (0x0086D710)
    // +0x39..+0x3C: the constructor sets (1, 1, 1, 0) through the folded setter
    // 0x0086BCC0
    bool softwareVP;                                      // +0x39
    bool hardwareVP;                                      // +0x3A
    bool pureHardwareVP;                                  // +0x3B
    bool mixedVP;                                         // +0x3C
    char pad_003D[0x3];                                   // +0x3D
    UINT minWidth;                                        // +0x40: 800 (constructor); EnumerateAdapters compares the
                                                          // mode's width
    UINT maxWidth;                                        // +0x44: -1
    UINT minHeight;                                       // +0x48: 600
    UINT maxHeight;                                       // +0x4C: -1
    UINT refreshMin;                                      // +0x50: 0
    UINT refreshMax;                                      // +0x54: -1
    UINT multisampleQualityMax;                           // +0x58: 0xFFFF; BuildMultiSampleTypeList caps
                                                          // the quality at it + 1
    ECBase::ECDynArray<D3DAdapterInfo *> adapterInfoList; // +0x5C: EnumerateAdapters, ClearAdapterInfoList
};
typedef char
    CD3DEnumeration_off_possibleDepthStencilFormats[offsetof(CD3DEnumeration, possibleDepthStencilFormats) == 0x8 ? 1
                                                                                                                  : -1];
typedef char CD3DEnumeration_off_requirePostPixelShaderBlending
    [offsetof(CD3DEnumeration, requirePostPixelShaderBlending) == 0x38 ? 1 : -1];
typedef char CD3DEnumeration_off_minWidth[offsetof(CD3DEnumeration, minWidth) == 0x40 ? 1 : -1];
typedef char CD3DEnumeration_off_adapterInfoList[offsetof(CD3DEnumeration, adapterInfoList) == 0x5C ? 1 : -1];
typedef char CD3DEnumeration_size[sizeof(CD3DEnumeration) == 0x6C ? 1 : -1];
