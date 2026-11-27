#pragma once
#include <d3d9.h>
#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "D3DDSMSConflict.h"

class D3DAdapterInfo;
class D3DDeviceInfo;

class D3DDeviceCombo {
public:
  D3DDeviceCombo(); // 0x0086D060

  UINT AdapterOrdinal;                                         // +0x0
  D3DDEVTYPE DeviceType;                                       // +0x4
  D3DFORMAT AdapterFormat;                                     // +0x8
  D3DFORMAT BackBufferFormat;                                  // +0xC
  volatile BOOL Windowed;                                      // +0x10
  ECBase::ECDynArray<D3DFORMAT> depthStencilFormatList;        // +0x14
  ECBase::ECDynArray<D3DMULTISAMPLE_TYPE> multiSampleTypeList; // +0x24
  ECBase::ECDynArray<DWORD> multiSampleQualityList;            // +0x34
  ECBase::ECDynArray<UINT> presentIntervalList;                // +0x44
  ECBase::ECDynArray<D3DDSMSConflict> dsmsConflictList;        // +0x54
  D3DAdapterInfo *adapterInfo;                                 // +0x64
  D3DDeviceInfo *volatile deviceInfo;                          // +0x68
};
typedef char D3DDeviceCombo_off_AdapterOrdinal
    [offsetof(D3DDeviceCombo, AdapterOrdinal) == 0x0 ? 1 : -1];
typedef char D3DDeviceCombo_off_Windowed
    [offsetof(D3DDeviceCombo, Windowed) == 0x10 ? 1 : -1];
typedef char D3DDeviceCombo_off_depthStencilFormatList
    [offsetof(D3DDeviceCombo, depthStencilFormatList) == 0x14 ? 1 : -1];
typedef char D3DDeviceCombo_off_multiSampleTypeList
    [offsetof(D3DDeviceCombo, multiSampleTypeList) == 0x24 ? 1 : -1];
typedef char D3DDeviceCombo_off_multiSampleQualityList
    [offsetof(D3DDeviceCombo, multiSampleQualityList) == 0x34 ? 1 : -1];
typedef char D3DDeviceCombo_off_presentIntervalList
    [offsetof(D3DDeviceCombo, presentIntervalList) == 0x44 ? 1 : -1];
typedef char D3DDeviceCombo_off_dsmsConflictList
    [offsetof(D3DDeviceCombo, dsmsConflictList) == 0x54 ? 1 : -1];
typedef char D3DDeviceCombo_off_adapterInfo
    [offsetof(D3DDeviceCombo, adapterInfo) == 0x64 ? 1 : -1];
typedef char D3DDeviceCombo_off_deviceInfo
    [offsetof(D3DDeviceCombo, deviceInfo) == 0x68 ? 1 : -1];
typedef char D3DDeviceCombo_size[sizeof(D3DDeviceCombo) == 0x6C ? 1 : -1];
