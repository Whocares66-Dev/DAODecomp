#pragma once
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ScopedLock.h"

// 0x004D7360. The shader loaders see this body through the holder assignment.
// VC8 then reads the optional shader from its argument slot, at 0x004FE30B and 0x004FE4B8.
inline void Multithreading::SynchSafePointerListBase::AddHolder(void *holder, bool weak)
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    holders.push_back(static_cast<SynchSafePointer<void> *>(holder));
    if (!strongCount && !weak)
        SynchSafeDeleteQueue::Get()->Remove(this);
    if (!weak)
        ++strongCount;
    lock.Unlock();
}
