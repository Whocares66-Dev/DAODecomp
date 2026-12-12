#pragma once
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ScopedLock.h"

// 0x004D7360. The shader loaders see this body through the holder assignment.
// VC8 then reads the optional shader from its argument slot, at 0x004FE30B and 0x004FE4B8.
inline __declspec(noinline) void Multithreading::SynchSafePointerListBase::AddHolder(const void *id, bool flag)
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    holders.push_back((Multithreading::SynchSafePointer<void> *)id);
    if (strongCount == 0)
    {
        if (flag)
            goto done;
        SynchSafeDeleteQueue::Get()->Remove(this);
    }
    else if (flag)
    {
        goto done;
    }
    ++strongCount;
done:
    lock.Unlock();
}
