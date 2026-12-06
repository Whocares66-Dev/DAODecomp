#include "PCH/CorePCH.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x004D7AE0
unsigned int Multithreading::SynchSafePointerListBase::ReleaseStrong()
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    --strongCount;
    unsigned int result = strongCount;
    if (strongCount == 0)
    {
        SynchSafeDeleteQueue::Get()->Add(this);
        lock.Unlock();
        return 0;
    }
    lock.Unlock();
    return result;
}

// FUNCTION: 0x004D7BA0
unsigned int Multithreading::SynchSafePointerListBase::AcquireStrong()
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ++strongCount;
    unsigned int result = strongCount;
    lock.Unlock();
    return result;
}

// FUNCTION: 0x004D7C20
int Multithreading::SynchSafePointerListBase::GetListByteSize()
{
    return holders.size() * sizeof(SynchSafePointer<void> *);
}
