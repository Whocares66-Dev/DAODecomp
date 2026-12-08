#pragma once
#include <d3d9.h>
#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "D3DDSMSConflict.h"

class D3DAdapterInfo;
class D3DDeviceInfo;

class D3DDeviceCombo
{
  public:
    D3DDeviceCombo(); // 0x0086D060

    UINT AdapterOrdinal;                                         // +0x0
    D3DDEVTYPE DeviceType;                                       // +0x4
    D3DFORMAT AdapterFormat;                                     // +0x8
    D3DFORMAT BackBufferFormat;                                  // +0xC
    volatile BOOL Windowed;                                      // +0x10
    ECBase::ECDynArray<D3DFORMAT> depthStencilFormatList;        // +0x14
    ECBase::ECDynArray<D3DMULTISAMPLE_TYPE> multiSampleTypeList; // +0x24
    ECBase::ECDynArray<UINT> multiSampleQualityList;             // +0x34
    ECBase::ECDynArray<UINT> presentIntervalList;                // +0x44
    ECBase::ECDynArray<D3DDSMSConflict> dsmsConflictList;        // +0x54
    D3DAdapterInfo *adapterInfo;                                 // +0x64
    D3DDeviceInfo *volatile deviceInfo;                          // +0x68
};
