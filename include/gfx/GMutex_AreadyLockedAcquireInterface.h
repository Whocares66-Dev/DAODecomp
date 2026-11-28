#ifndef INC_GMUTEX_AREADYLOCKEDACQUIREINTERFACE_H
#define INC_GMUTEX_AREADYLOCKEDACQUIREINTERFACE_H

// GMutex_AreadyLockedAcquireInterface (sic): the acquire interface a locked
// GMutex hands out. RTTI base GAcquireInterface, vftable 0x00AE08D4 (8 slots).
// It is a member of a larger object (the mutex locker built at 0x00418160
// stores the vftable at its +0xC and the mutex pointer at its +0x10, i.e. +4 of
// this object), so the exe has no allocation of its own: the size is the proven
// extent, vptr + pMutex = 8. Slots: 0 destructor 0x004186B0, 1 CanAcquire
// (ReturnTrue 0x004137C0), 2 TryAcquire 0x00418130, 3 TryAcquireCommit
// 0x00418140, 4 TryAcquireCancel 0x00418150, 5 AddRef (NoOp 0x005BDCF0), 6
// Release (NoOp_4 0x00455850), 7 SetRefCountMode (ReturnTrue_4 0x00722AE0).

#include "GThreads.h"

#ifndef GFC_NO_THREADSUPPORT

class GMutex_AreadyLockedAcquireInterface : public GAcquireInterface
{
  public:
    GMutex *pMutex; // +4: the locker stores its mutex argument here (0x0041817A)

    GMutex_AreadyLockedAcquireInterface()
    {
        pMutex = 0;
    }

    virtual bool TryAcquire();       // 0x00418130
    virtual bool CanAcquire();       // slot 1, returns true
    virtual bool TryAcquireCommit(); // 0x00418140
    virtual bool TryAcquireCancel(); // 0x00418150

    virtual void AddRef()
    {
    }
    virtual void Release(UInt flagsArg = 0)
    {
        GUNUSED(flagsArg);
    }
    virtual bool SetRefCountMode(UInt refCountFlagsArg)
    {
        GUNUSED(refCountFlagsArg);
        return true;
    }
};

#endif

#endif
