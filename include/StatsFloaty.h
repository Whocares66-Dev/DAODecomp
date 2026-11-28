#pragma once
#include "Floaty.h"
#include <stddef.h>

class StatsFloaty : public Floaty
{
  public:
    virtual void Init(bool announce, void *obj,
                      unsigned int id); // override slot 1, 0x00764A40
    virtual bool IsKind(int kind);      // override slot 2, 0x007645D0
    virtual void Update(float dt);      // override slot 4, 0x00764E40
                                        // (Floaty::Update(float) in the base)
    StatsFloaty();                      // 0x007645C0

    int unk4C;     // +0x4C
    __int64 unk50; // +0x50
    __int64 unk58; // +0x58
};
typedef char StatsFloaty_off_unk4C[offsetof(StatsFloaty, unk4C) == 0x4C ? 1 : -1];
typedef char StatsFloaty_off_unk50[offsetof(StatsFloaty, unk50) == 0x50 ? 1 : -1];
typedef char StatsFloaty_off_unk58[offsetof(StatsFloaty, unk58) == 0x58 ? 1 : -1];
