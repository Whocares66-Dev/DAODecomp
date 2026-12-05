#include "PCH/CorePCH.h"

void __cdecl operator delete(void *) throw();
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include <stddef.h>

void __cdecl _invalid_parameter_noinfo();

namespace Clock
{
unsigned __int64 __cdecl Microseconds();
}

namespace
{
typedef Multithreading::SynchSafeDeleteQueue StdLayoutClass0;
typedef char StdOffset0_queue[offsetof(StdLayoutClass0, queue) == 0x0 ? 1 : -1];
typedef char StdOffset0_drainMutex[offsetof(StdLayoutClass0, drainMutex) == 0x10 ? 1 : -1];
typedef char StdOffset0_addMutex[offsetof(StdLayoutClass0, addMutex) == 0x30 ? 1 : -1];
typedef char StdOffset0_flag[offsetof(StdLayoutClass0, flag) == 0x50 ? 1 : -1];
typedef char StdOffset0_pad_0051[offsetof(StdLayoutClass0, pad_0051) == 0x51 ? 1 : -1];
} // namespace

// From
// src/Core/0x004CAA00_Multithreading_SynchSafeDeleteQueue_IsStillReferenced.cpp
// FUNCTION: 0x004CAA00
bool Multithreading::SynchSafeDeleteQueue::IsStillReferenced(SynchSafePointerListBase *obj)
{
    if (obj != 0)
    {
        if (!obj->IsUnreferenced())
        {
            return true;
        }
    }
    return false;
}

// From src/Core/0x004CAAE0_Multithreading_SynchSafeDeleteQueue_Remove.cpp
// FUNCTION: 0x004CAAE0
void Multithreading::SynchSafeDeleteQueue::Remove(SynchSafePointerListBase *p)
{
    if (flag != 1)
    {
        ScopedLock lock(&addMutex, false);
        lock.Lock(-1);
        unsigned int i = 0;
        for (; i < queue.size(); ++i)
        {
            if (queue[i] == p)
                break;
        }
        if (i < queue.size())
            queue.erase(queue.begin() + i, queue.begin() + i + 1);
        lock.Unlock();
    }
}

// From
// src/Core/0x004CAC60_Multithreading_SynchSafeDeleteQueue_SynchSafeDeleteQueue.cpp
// FUNCTION: 0x004CAC60
Multithreading::SynchSafeDeleteQueue::~SynchSafeDeleteQueue()
{
    while (!queue.empty())
    {
        SynchSafePointerListBase *&p = queue.back();
        if (p != 0)
        {
            delete p;
        }
        queue.pop_back();
    }
}

// From
// src/Core/0x004CADD0_Multithreading_SynchSafeDeleteQueue_DeleteUnreferenced.cpp
// FUNCTION: 0x004CADD0
void Multithreading::SynchSafeDeleteQueue::DeleteUnreferenced(bool param_1)
{
    ScopedLock lock(&drainMutex, false);
    if (param_1)
    {
        lock.Lock(-1);
    }
    else
    {
        if (!lock.Lock(0))
        {
            return;
        }
    }
    unsigned __int64 start = Clock::Microseconds();
    queue.erase(std::remove_if(queue.begin(), queue.end(), IsStillReferenced), queue.end());
    while (!queue.empty())
    {
        SynchSafePointerListBase *obj = queue.back();
        queue.pop_back();
        if (obj != 0 && obj->IsUnreferenced())
        {
            delete obj;
        }
        if (!param_1)
        {
            unsigned __int64 now = Clock::Microseconds();
            if (now - start > 1000)
            {
                break;
            }
        }
    }
}

// From
// src/Core/0x004CAF60_Multithreading_SynchSafeDeleteQueue_SynchSafeDeleteQueue.cpp
// FUNCTION: 0x004CAF60
Multithreading::SynchSafeDeleteQueue::SynchSafeDeleteQueue() : drainMutex(true, 3), addMutex(true, 3)
{
    flag = 0;
}

// From src/Core/0x004CAFD0_Multithreading_SynchSafeDeleteQueue_Get.cpp
// FUNCTION: 0x004CAFD0
Multithreading::SynchSafeDeleteQueue *Multithreading::SynchSafeDeleteQueue::Get()
{
    static Multithreading::SynchSafeDeleteQueue s_instance;
    return &s_instance;
}

// From src/Core/0x004CB040_Multithreading_SynchSafeDeleteQueue_Add.cpp
// FUNCTION: 0x004CB040
void Multithreading::SynchSafeDeleteQueue::Add(SynchSafePointerListBase *p)
{
    if (flag == 1)
    {
        if (p != 0)
        {
            delete p;
        }
    }
    else
    {
        ScopedLock lock(&addMutex, false);
        lock.Lock(-1);
        unsigned n = queue.size();
        unsigned i = 0;
        SynchSafePointerListBase *item = p;
        do
        {
            if (i >= n)
            {
                queue.push_back(p);
                break;
            }
        } while (queue[i++] != item);
        lock.Unlock();
    }
}
