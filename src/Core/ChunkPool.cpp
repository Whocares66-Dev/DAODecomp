#include "ChunkPool.h"

// The exe calls the record array's element access out of line in Acquire (the
// other functions inline it), and its resize(n) out of line in Grow.
// FUNCTION: 0x00616C40 ECBase::ECDynArray<CameraRigBehaviour*>::operator[]
template __declspec(noinline) CameraRigBehaviour *&ECBase::ECDynArray<CameraRigBehaviour *>::operator[](unsigned int);
template <> void std::vector<CameraRigBehaviour *>::resize(size_type);

namespace
{
// the record's address with the access inline, as Release and ReleaseAll have
// it
template <class T> __forceinline T *RecordAt(ECBase::ECDynArray<T> &records, unsigned int i)
{
    if (i < records.InlineSize())
        return &records.CheckedAt(i);
    return &ECBase::ECDynArray<T>::s_default;
}
} // namespace

// From src/Core/0x006B3FC0_ChunkPool_Grow.cpp
// FUNCTION: 0x006B3FC0
template <int N> bool ChunkPool<N>::Grow(unsigned int count)
{
    unsigned int n = count > 1 ? count : 1;
    char *chunk = (char *)::operator new(n * N);
    if (chunk == 0)
    {
        return false;
    }
    chunks.push_back((void *)chunk);
    unsigned int used = records.size();
    records.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, chunk = (char *)chunk + N)
    {
        records[used + i] = (typename ChunkRecord<N>::Type)chunk;
    }
    return true;
}

template bool ChunkPool<8>::Grow(unsigned int count);

// From src/Core/0x006C37F0_ChunkPool_Release.cpp
// FUNCTION: 0x006C37F0
template <int N> void ChunkPool<N>::Release(typename ChunkRecord<N>::Type *value)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*value);
    if (idx == (unsigned int)-1)
        return;
    if (idx >= usedCount)
        return;
    --usedCount;
    *RecordAt(records, idx) = *RecordAt(records, usedCount);
    *RecordAt(records, usedCount) = *value;
    *value = 0;
}
template void ChunkPool<160>::Release(CameraRigBehaviour **);

// From src/Core/0x006C3910_ChunkPool_ReleaseAll.cpp
// FUNCTION: 0x006C3910
template <int N> void ChunkPool<N>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            Release(RecordAt(records, i));
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

template void ChunkPool<160>::ReleaseAll();

// From src/Core/0x006C3A30_ChunkPool_ChunkPool.cpp
// FUNCTION: 0x006C3A30
template <int N> ChunkPool<N>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (chunks.size() > 0)
    {
        do
        {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < chunks.size());
    }
}

template ChunkPool<160>::~ChunkPool();

// From src/Core/0x006C3AE0_ChunkPool_Grow.cpp
namespace
{
// The record's address from the byte offset the loop carries, as the exe
// computes it: the start is read, then the offset is added from its stack slot
// (a barrier keeps the two apart).
__forceinline void RecordAtOffset(ECBase::ECDynArray<CameraRigBehaviour *> &records, unsigned int idx,
                                  const volatile unsigned int &off, CameraRigBehaviour **&result)
{
    if (idx < records.InlineSize())
    {
        result = records.RawFirst();
        _ReadWriteBarrier();
        result = (CameraRigBehaviour **)((char *)result + off);
    }
    else
    {
        result = &ECBase::ECDynArray<CameraRigBehaviour *>::s_default;
    }
}
} // namespace

// FUNCTION: 0x006C3AE0
template <> bool ChunkPool<160>::Grow(unsigned int n)
{
    unsigned int cnt = n;
    if (cnt <= 1)
    {
        cnt = 1;
    }
    void *p = ::operator new(cnt * 160);
    if (p == 0)
    {
        return false;
    }
    n = (unsigned int)p;
    chunks.push_back(reinterpret_cast<void *const &>(n));
    ECBase::ECDynArray<CameraRigBehaviour *> *list = &records;
    unsigned int idx = list->size();
    list->resize(idx + cnt);
    if (cnt > 0)
    {
        n = idx * 4;
        do
        {
            CameraRigBehaviour **slot;
            RecordAtOffset(*list, idx, n, slot);
            _ReadWriteBarrier();
            n = n + 4;
            *slot = (CameraRigBehaviour *)p;
            idx = idx + 1;
            p = (char *)p + 160;
            cnt = cnt - 1;
        } while (cnt != 0);
    }
    return true;
}

// From src/Core/0x006C3B90_ChunkPool_Acquire.cpp
// FUNCTION: 0x006C3B90
template <int N> void *ChunkPool<N>::Acquire()
{
    void *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = (void *)*RecordAt(records, idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = (void *)records[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

template void *ChunkPool<160>::Acquire();

// From src/Core/0x006C3DD0_ChunkPool_ChunkPool.cpp
// FUNCTION: 0x006C3DD0
template <int N> ChunkPool<N>::ChunkPool(unsigned int count) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

template ChunkPool<160>::ChunkPool(unsigned int count);

// From src/Core/0x006C3E60_ChunkPool_AcquireAndInit.cpp
// FUNCTION: 0x006C3E60
template <int N> void *ChunkPool<N>::AcquireAndInit()
{
    CameraRigBehaviour *obj = (CameraRigBehaviour *)Acquire();
    if (obj != 0)
    {
        obj->CameraRigBehaviour::CameraRigBehaviour();
    }
    return obj;
}

template void *ChunkPool<160>::AcquireAndInit();

// The 8-byte pool's (CCCreature::LockedQueue's base; ~ChunkPool<8> 0x006AF790 calls ReleaseAll): the
// same bodies, emitted with the creature code.
// FUNCTION: 0x006AEC30
template <> void ChunkPool<8>::Release(ChunkRecord8 **value)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*value);
    if (idx == (unsigned int)-1)
        return;
    if (idx >= usedCount)
        return;
    --usedCount;
    *RecordAt(records, idx) = *RecordAt(records, usedCount);
    *RecordAt(records, usedCount) = *value;
    *value = 0;
}

// FUNCTION: 0x006AF390
template <> void ChunkPool<8>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            Release(RecordAt(records, i));
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}
