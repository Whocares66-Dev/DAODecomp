#pragma once
#include "Floaty.h"
#include <stddef.h>
class CCObject;

class StatsFloaty : public Floaty
{
  public:
    virtual void Init(bool announce, CCObject *obj,
                      unsigned int id); // override slot 1, 0x00764A40
    virtual bool IsKind(int kind);      // override slot 2, 0x007645D0
    virtual void Update(float dt);      // override slot 4, 0x00764E40
                                        // (Floaty::Update(float) in the base)
    StatsFloaty();                      // 0x007645C0

    int unk4C; // +0x4C

    struct StatsSnapshot
    {
        int flags;
        int currentHealth;
        int totalHealth;
        int rank;
    };
    __declspec(align(8)) StatsSnapshot lastStats; // +0x50
};
typedef char StatsFloaty_snapshot_size[sizeof(StatsFloaty::StatsSnapshot) == 0x10 ? 1 : -1];
typedef char StatsFloaty_off_unk4C[offsetof(StatsFloaty, unk4C) == 0x4C ? 1 : -1];
typedef char StatsFloaty_off_lastStats[offsetof(StatsFloaty, lastStats) == 0x50 ? 1 : -1];
typedef char StatsFloaty_size[sizeof(StatsFloaty) == 0x60 ? 1 : -1];
