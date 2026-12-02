#include "Multithreading/ScopedLock.h"           // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerListBase.h"

// the exe calls push_back out of line (0x0049D170: one folded body for 4-byte
// elements)
template <>
void std::vector<Multithreading::SynchSafePointer<void> *>::push_back(
    Multithreading::SynchSafePointer<void> *const &value);

// From
// src/Core/0x004D7220_Multithreading_SynchSafePointerListBase_RemoveHolder.cpp
// FUNCTION: 0x004D7220
void Multithreading::SynchSafePointerListBase::RemoveHolder(unsigned int id, bool flag)
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Multithreading::SynchSafePointer<void> **begin;
    Multithreading::SynchSafePointer<void> **end;
    holders.GetRange(&begin, &end);
    for (Multithreading::SynchSafePointer<void> **p = begin; p < end; ++p)
    {
        if ((unsigned int)*p == id)
        {
            holders.RemoveAt((unsigned int)(p - begin));
            break;
        }
    }
    if (strongCount != 0)
    {
        if (!flag)
        {
            --strongCount;
        }
        if (strongCount == 0)
        {
            lock.Unlock();
            SynchSafeDeleteQueue::Get()->Add(this);
        }
        else
        {
            lock.Unlock();
        }
    }
}

// From
// src/Core/0x004D7360_Multithreading_SynchSafePointerListBase_AddHolder.cpp
// FUNCTION: 0x004D7360
void Multithreading::SynchSafePointerListBase::AddHolder(const void *id, bool flag)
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

// From
// src/Core/0x004D7AE0_Multithreading_SynchSafePointerListBase_ReleaseStrong.cpp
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

// From
// src/Core/0x004D7BA0_Multithreading_SynchSafePointerListBase_AcquireStrong.cpp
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

// From
// src/Core/0x004F45B0_Multithreading_SynchSafePointerListBase_AddHolder.cpp
// FUNCTION: 0x004F45B0
void Multithreading::SynchSafePointerListBase::AddHolder(const void *id, bool flag) const
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    holders.push_back((Multithreading::SynchSafePointer<void> *)id);
    if (strongCount == 0)
    {
        if (flag)
            goto done;
        SynchSafeDeleteQueue::Get()->Remove(const_cast<SynchSafePointerListBase *>(this));
    }
    else if (flag)
    {
        goto done;
    }
    ++strongCount;
done:
    lock.Unlock();
}

// From
// src/Core/0x004FA1E0_Multithreading_SynchSafePointerListBase_SynchSafePointerListBase.cpp
// FUNCTION: 0x004FA1E0
Multithreading::SynchSafePointerListBase::~SynchSafePointerListBase()
{
}

// From
// src/Core/0x004FA240_Multithreading_SynchSafePointerListBase_IsUnreferenced.cpp
// FUNCTION: 0x004FA240
bool Multithreading::SynchSafePointerListBase::IsUnreferenced() const
{
    if (strongCount == 0)
        return true;
    return false;
}

// From
// src/Core/0x004FA3D0_Multithreading_SynchSafePointerListBase_SynchSafePointerListBase.cpp
// FUNCTION: 0x004FA3D0
Multithreading::SynchSafePointerListBase::SynchSafePointerListBase() : holders(0), mutex(true, 0)
{
}

// From src/Core/0x00538C90_Multithreading_SynchSafePointerListBase_Remove.cpp
// FUNCTION: 0x00538C90
void Multithreading::SynchSafePointerListBase::Remove(unsigned int id, bool flag)
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Multithreading::SynchSafePointer<void> **begin;
    Multithreading::SynchSafePointer<void> **end;
    holders.GetRange(&begin, &end);
    for (Multithreading::SynchSafePointer<void> **p = begin; p < end; ++p)
    {
        if ((unsigned int)*p == id)
        {
            holders.RemoveAt((unsigned int)(p - begin));
            break;
        }
    }
    if (strongCount != 0)
    {
        if (!flag)
        {
            --strongCount;
        }
        if (strongCount == 0)
        {
            lock.Unlock();
            SynchSafeDeleteQueue::Get()->Add(this);
        }
        else
        {
            lock.Unlock();
        }
    }
}

// FUNCTION: 0x004D7C20
int Multithreading::SynchSafePointerListBase::GetListByteSize()
{
    return holders.size() * sizeof(SynchSafePointer<void> *);
}
