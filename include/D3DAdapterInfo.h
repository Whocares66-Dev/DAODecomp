#pragma once
#include <d3d9.h>
#include <stddef.h>
#include "ECBase/ECDynArray.h"

class D3DDeviceInfo;

class D3DAdapterInfo {
public:
  ~D3DAdapterInfo(); // 0x0086DA10

  UINT AdapterOrdinal;                                // +0x0
  D3DADAPTER_IDENTIFIER9 AdapterIdentifier;           // +0x4
  ECBase::ECDynArray<D3DDISPLAYMODE> displayModeList; // +0x450
  ECBase::ECDynArray<D3DDeviceInfo *> deviceInfoList; // +0x460
};
typedef char D3DAdapterInfo_off_AdapterIdentifier
    [offsetof(D3DAdapterInfo, AdapterIdentifier) == 0x4 ? 1 : -1];
typedef char D3DAdapterInfo_off_displayModeList
    [offsetof(D3DAdapterInfo, displayModeList) == 0x450 ? 1 : -1];
typedef char D3DAdapterInfo_off_deviceInfoList
    [offsetof(D3DAdapterInfo, deviceInfoList) == 0x460 ? 1 : -1];
typedef char D3DAdapterInfo_size[sizeof(D3DAdapterInfo) == 0x470 ? 1 : -1];
