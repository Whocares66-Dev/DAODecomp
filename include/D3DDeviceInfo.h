#pragma once
#include <d3d9.h>
#include <stddef.h>
#include "ECBase/ECDynArray.h"

class D3DDeviceCombo;

class D3DDeviceInfo
{
  public:
    ~D3DDeviceInfo(); // 0x0086D560

    int unk0;                                    // +0x0
    D3DDEVTYPE DevType;                          // +0x4
    D3DCAPS9 Caps;                               // +0x8
    ECBase::ECDynArray<D3DDeviceCombo *> combos; // +0x138
};
typedef char D3DDeviceInfo_off_DevType[offsetof(D3DDeviceInfo, DevType) == 0x4 ? 1 : -1];
typedef char D3DDeviceInfo_off_Caps[offsetof(D3DDeviceInfo, Caps) == 0x8 ? 1 : -1];
typedef char D3DDeviceInfo_off_combos[offsetof(D3DDeviceInfo, combos) == 0x138 ? 1 : -1];
typedef char D3DDeviceInfo_size[sizeof(D3DDeviceInfo) == 0x148 ? 1 : -1];
