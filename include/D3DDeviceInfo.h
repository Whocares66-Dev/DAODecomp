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
