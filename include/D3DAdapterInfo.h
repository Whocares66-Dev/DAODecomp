#pragma once
#include <d3d9.h>
#include <stddef.h>
#include "ECBase/ECDynArray.h"

class D3DDeviceInfo;

class D3DAdapterInfo
{
  public:
    ~D3DAdapterInfo(); // 0x0086DA10

    UINT AdapterOrdinal;                                // +0x0
    D3DADAPTER_IDENTIFIER9 AdapterIdentifier;           // +0x4
    ECBase::ECDynArray<D3DDISPLAYMODE> displayModeList; // +0x450
    ECBase::ECDynArray<D3DDeviceInfo *> deviceInfoList; // +0x460
};
