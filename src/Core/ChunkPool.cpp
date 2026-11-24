#include "../../include/ChunkPool.h"

// VC8 checked vectors share this storage layout with ECDynArray.
namespace {
__forceinline unsigned int* GetRecordAt(std::vector<unsigned int>& records, unsigned int i) {
    ECBase::ECDynArray<unsigned int>& items = *(ECBase::ECDynArray<unsigned int>*)&records;
    if (i < items.size()) return &items.Checked(i);
    return (unsigned int*)&DAT_00C355F8;
}
__forceinline unsigned int& RecordRef(std::vector<unsigned int>& records, unsigned int i) {
    ECBase::ECDynArray<unsigned int>& items = *(ECBase::ECDynArray<unsigned int>*)&records;
    if (i < items.size()) return items.Checked(i);
    return DAT_00c33ae4;
}
}

// From src/Core/0x006B3FC0_ChunkPool_Grow.cpp
// FUNCTION: 0x006B3FC0
template<int N>
bool ChunkPool<N>::Grow(unsigned int count)
{
    unsigned int n = count > 1 ? count : 1;
    char* chunk = (char*)::operator new(n * N);
    if (chunk == 0) {
        return false;
    }
    chunks.push_back((void*)chunk);
    std::vector<unsigned int>& recs = records;
    unsigned int used = ((ECBase::ECDynArray<unsigned int>*)&recs)->size();
    recs.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, chunk = (char*)chunk + N) {
        *(void**)GetRecordAt(recs, used + i) = chunk;
    }
    return true;
}

template bool ChunkPool<8>::Grow(unsigned int count);

// From src/Core/0x006C37F0_ChunkPool_Release.cpp
// FUNCTION: 0x006C37F0
template<int N> void ChunkPool<N>::Release(unsigned int* value) {
 Multithreading::ScopedLock lock(&mutex, false);
 lock.Lock(-1);
 unsigned int idx = ((Core*)&records)->VectorIndexOf(value);
 if (idx == (unsigned int)-1) return;
 if (idx >= usedCount) return;
 --usedCount;
 RecordRef(records, idx) = RecordRef(records, usedCount);
 RecordRef(records, usedCount) = *value;
 *value = 0;
}
template void ChunkPool<160>::Release(unsigned int*);

// From src/Core/0x006C3910_ChunkPool_ReleaseAll.cpp
// FUNCTION: 0x006C3910
template<int N>
void ChunkPool<N>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0) {
        do {
            unsigned int* ref;
            if (i < ((ECBase::ECDynArray<unsigned int>*)&records)->size()) {
                ref = ((ECBase::ECDynArray<unsigned int>*)&records)->first + i;
            } else {
                ref = &ECBase::ECDynArray<unsigned int>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

template void ChunkPool<160>::ReleaseAll();

// From src/Core/0x006C3A30_ChunkPool_ChunkPool.cpp
// FUNCTION: 0x006C3A30
template<int N>
ChunkPool<N>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int>*)this)->size() > 0) {
        do {
            ECBase::ECDynArray<void*>* b = (ECBase::ECDynArray<void*>*)&chunks;
            ::operator delete(*(void**)b->At(i));
            ++i;
        } while (i < ((std::vector<unsigned int>*)this)->size());
    }
}

template ChunkPool<160>::~ChunkPool();

// From src/Core/0x006C3AE0_ChunkPool_Grow.cpp
// FUNCTION: 0x006C3AE0
template<>
bool ChunkPool<160>::Grow(unsigned int n)
{
    unsigned int cnt = n;
    if (cnt <= 1) {
        cnt = 1;
    }
    void* p = ::operator new(cnt * 0xa0);
    if (p == 0) {
        return false;
    }
    n = (unsigned int)p;
    ((std::vector<unsigned int>*)this)->push_back(n);
    std::vector<unsigned int>* fl = &records;
    unsigned int idx = ((ECBase::ECDynArray<unsigned int>*)fl)->size();
    fl->resize(idx + cnt);
    if (cnt > 0) {
        n = idx * 4;
        do {
            unsigned int* slot;
            ((ECBase::ECDynArray<unsigned int>*)fl)->AtOffset(idx, n, slot);
            _ReadWriteBarrier();
            n = n + 4;
            *slot = (unsigned int)p;
            idx = idx + 1;
            p = (char*)p + 0xa0;
            cnt = cnt - 1;
        } while (cnt != 0);
    }
    return true;
}



// From src/Core/0x006C3B90_ChunkPool_Acquire.cpp
// FUNCTION: 0x006C3B90
template<int N>
void* ChunkPool<N>::Acquire()
{
    void* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = ((ECBase::ECDynArray<unsigned int>*)&records)->size();
        unsigned int idx = usedCount;
        if (idx < count) {
            usedCount = idx + 1;
            result = *(void**)(*(ECBase::ECDynArray<unsigned int>*)&records)[idx];
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(void**)(*(ECBase::ECDynArray<unsigned int>*)&records)[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

template void* ChunkPool<160>::Acquire();

// From src/Core/0x006C3DD0_ChunkPool_ChunkPool.cpp
// FUNCTION: 0x006C3DD0
template<int N>
ChunkPool<N>::ChunkPool(unsigned int count)
    : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0) {
        Grow(count);
    }
}

template ChunkPool<160>::ChunkPool(unsigned int count);

// From src/Core/0x006C3E60_ChunkPool_AcquireAndInit.cpp
// FUNCTION: 0x006C3E60
template <int N>
void* ChunkPool<N>::AcquireAndInit()
{
    CameraRigBehaviour* obj = (CameraRigBehaviour*)Acquire();
    if (obj != 0) {
        obj->CameraRigBehaviour::CameraRigBehaviour();
    }
    return obj;
}

template void* ChunkPool<160>::AcquireAndInit();
