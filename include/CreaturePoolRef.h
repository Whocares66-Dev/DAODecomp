#pragma once
// CreaturePoolRef: owns a CreaturePool and deletes it on destruction; sizeof 0x4, no virtual slots.
#include <stddef.h>
#include "CreaturePool.h"

class CreaturePoolRef
{
  public:
    // inline: CCCreature's constructors store 0 at +0xB60 between their
    // AttackRecordList and userSelected members (0x006BAE77)
    CreaturePoolRef() : ptr(0)
    {
    }
    ~CreaturePoolRef()
    {
        delete ptr;
    }
    operator CreaturePool *() const
    {
        return ptr;
    }
    void Ensure(const ECBase::ECString &name); // 0x0069FCC0
    unsigned char GetAvailable();              // 0x0069E310
    ECBase::ECString GetName();                // 0x0069E280
    void SetAvailable(bool available);         // 0x0069E300

    CreaturePool *ptr; // +0x0
};
