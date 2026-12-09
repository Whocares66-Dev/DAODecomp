#pragma once
#include "Floaty.h"
#include <stddef.h>
class CCObject;

class StatsFloaty : public Floaty
{
  public:
    virtual void Init(bool announce, void *obj,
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
        bool operator==(const StatsSnapshot &other) const
        {
            return flags == other.flags && currentHealth == other.currentHealth && totalHealth == other.totalHealth &&
                   rank == other.rank;
        }
    };
    __declspec(align(8)) StatsSnapshot lastStats; // +0x50
};
