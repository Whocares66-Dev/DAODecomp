#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h"  // verified class header (tools/adopt.py)

// The adopted headers already supply the vector and mutex declarations.
#define DAO_DECL_VECTOR
#define DAO_DECL_MUTEX
#include "../../include/Multithreading/SynchSafePointerListBase.h"

// The executable supplies these out-of-line vector members.
namespace std {
template<> vector<void*>::vector(size_type count);
template<> void vector<void*>::_Tidy() throw();
}

namespace Core {
class Core {
public:
    void GetVectorRange(void* outBegin, void* outEnd);

};
}

__forceinline void PushHolder(ECBase::ECDynArray<unsigned int>& v, unsigned int x) { reinterpret_cast<std::vector<unsigned int>&>(v).push_back(x); }

#define holders (*reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(&list))
#define mutexPad mutex

// From src/Core/0x004D7220_Multithreading_SynchSafePointerListBase_RemoveHolder.cpp
// FUNCTION: 0x004D7220
void Multithreading::SynchSafePointerListBase::RemoveHolder(unsigned int id, bool flag)
{
    ScopedLock lock(&mutexPad, false);
    lock.Lock(-1);
    unsigned int* begin;
    unsigned int* end;
    reinterpret_cast<Core::Core*>(&holders)->GetVectorRange(&begin, &end);
    for (unsigned int* p = begin; p < end; ++p) {
        if (*p == id) {
            holders.RemoveAt((unsigned int)(p - begin));
            break;
        }
    }
    if (strongCount != 0) {
        if (!flag) {
            --strongCount;
        }
        if (strongCount == 0) {
            lock.Unlock();
            SynchSafeDeleteQueue::Get()->Add(this);
        } else {
            lock.Unlock();
        }
    }
}

// From src/Core/0x004D7360_Multithreading_SynchSafePointerListBase_AddHolder.cpp
// FUNCTION: 0x004D7360
void Multithreading::SynchSafePointerListBase::AddHolder(unsigned int id, bool flag)
{
    ScopedLock lock(&mutexPad, false);
    lock.Lock(-1);
    PushHolder(holders, id);
    if (strongCount == 0) {
        if (flag) goto done;
        SynchSafeDeleteQueue::Get()->Remove(this);
    } else if (flag) {
        goto done;
    }
    ++strongCount;
done:
    lock.Unlock();
}

// From src/Core/0x004F45B0_Multithreading_SynchSafePointerListBase_AddHolder.cpp
// FUNCTION: 0x004F45B0
void Multithreading::SynchSafePointerListBase::AddHolder(unsigned int id, bool flag) const
{
    ScopedLock lock(&mutexPad, false);
    lock.Lock(-1);
    PushHolder(holders, id);
    if (strongCount == 0) {
        if (flag) goto done;
        SynchSafeDeleteQueue::Get()->Remove(const_cast<SynchSafePointerListBase*>(this));
    } else if (flag) {
        goto done;
    }
    ++strongCount;
done:
    lock.Unlock();
}

// From src/Core/0x004D7AE0_Multithreading_SynchSafePointerListBase_ReleaseStrong.cpp
// FUNCTION: 0x004D7AE0
unsigned int Multithreading::SynchSafePointerListBase::ReleaseStrong()
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    --strongCount;
    unsigned int result = strongCount;
    if (strongCount == 0) {
        SynchSafeDeleteQueue::Get()->Add(this);
        lock.Unlock();
        return 0;
    }
    lock.Unlock();
    return result;
}

// From src/Core/0x004D7BA0_Multithreading_SynchSafePointerListBase_AcquireStrong.cpp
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

// From src/Core/0x004FA1E0_Multithreading_SynchSafePointerListBase_SynchSafePointerListBase.cpp
// FUNCTION: 0x004FA1E0
Multithreading::SynchSafePointerListBase::~SynchSafePointerListBase()
{
}

// From src/Core/0x004FA240_Multithreading_SynchSafePointerListBase_IsUnreferenced.cpp
// FUNCTION: 0x004FA240
bool Multithreading::SynchSafePointerListBase::IsUnreferenced() const
{
    if (strongCount == 0)
        return true;
    return false;
}

// From src/Core/0x004FA3D0_Multithreading_SynchSafePointerListBase_SynchSafePointerListBase.cpp
// FUNCTION: 0x004FA3D0
Multithreading::SynchSafePointerListBase::SynchSafePointerListBase()
    : list(0), mutex(true, 0)
{
}

// From src/Core/0x00538C90_Multithreading_SynchSafePointerListBase_Remove.cpp
// FUNCTION: 0x00538C90
void Multithreading::SynchSafePointerListBase::Remove(unsigned int id, bool flag)
{
    ScopedLock lock(&mutexPad, false);
    lock.Lock(-1);
    unsigned int* begin;
    unsigned int* end;
    reinterpret_cast<Core::Core*>(&holders)->GetVectorRange(&begin, &end);
    for (unsigned int* p = begin; p < end; ++p) {
        if (*p == id) {
            holders.RemoveAt((unsigned int)(p - begin));
            break;
        }
    }
    if (strongCount != 0) {
        if (!flag) {
            --strongCount;
        }
        if (strongCount == 0) {
            lock.Unlock();
            SynchSafeDeleteQueue::Get()->Add(this);
        } else {
            lock.Unlock();
        }
    }
}


