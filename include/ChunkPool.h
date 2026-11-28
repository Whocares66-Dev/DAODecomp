#pragma once
#include <Multithreading/Mutex.h>
#include <Multithreading/ScopedLock.h>
#include <CameraRigBehaviour.h>

#include <vector>
#include <ECBase/ECDynArray.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
extern void *DAT_00C355F8;
extern unsigned int DAT_00c33ae4;

// Keep these library operations out of line, as in the executable.
template <> std::vector<void *>::~vector() throw();
template <> std::vector<unsigned int>::~vector() throw();
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::vector<unsigned int>::push_back(const unsigned int &);
template <> void std::vector<unsigned int>::resize(size_type);
template <> void std::vector<int>::resize(size_type);
template <> std::vector<void *>::size_type std::vector<void *>::size() const;

// The 8-byte pool (LockedQueue's base) keeps its records in an array of another
// element type than the 160-byte one: its default element is a different object
// (0x00C355F8 against 0x00C33AE4). Both are 4 bytes; the type is not known.
template <int N> struct ChunkRecord
{
    typedef unsigned int Type;
};
template <> struct ChunkRecord<8>
{
    typedef int Type;
};

template <int N> class ChunkPool
{
  public:
    ChunkPool(unsigned int count);
    ~ChunkPool();
    bool Grow(unsigned int count);
    void Release(unsigned int *value);
    void ReleaseAll();
    void *Acquire();
    void *AcquireAndInit();
    ECBase::ECDynArray<void *> chunks;                         // +0x00
    ECBase::ECDynArray<typename ChunkRecord<N>::Type> records; // +0x10
    unsigned int usedCount;                                    // +0x20
    Multithreading::Mutex mutex;                               // +0x24, sizeof = 0x44
};

// The 8-byte pool constructor is inlined into LockedQueue's constructor.
template <>
__forceinline ChunkPool<8>::ChunkPool(unsigned int count) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0)
        Grow(count);
}
