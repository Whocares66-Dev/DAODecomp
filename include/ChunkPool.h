#pragma once
#include <Multithreading/Mutex.h>
#include <Multithreading/ScopedLock.h>
#include <CameraRigBehaviour.h>

#include <vector>
#include <ECBase/ECDynArray.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
extern void *DAT_00C355F8;

struct ChunkRecord8
{
    unsigned int a;
    unsigned int b;
};

// Keep these library operations out of line, as in the executable.
template <> std::vector<void *>::~vector() throw();
template <> std::vector<unsigned int>::~vector() throw();
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::vector<unsigned int>::resize(size_type);
template <> void std::vector<int>::resize(size_type);
template <> inline __declspec(noinline) void std::vector<ChunkRecord8 *>::resize(size_type n)
{
    resize(n, 0);
}
template <> std::vector<void *>::size_type std::vector<void *>::size() const;

// The records: the 160-byte pool's are its CameraRigBehaviours (their array's
// default element 0x00C33AE4 is the one CameraRig::behaviours uses); the 8-byte
// pool (LockedQueue's base) keeps 8-byte record pointers (default 0x00C355F8).
template <int N> struct ChunkRecord
{
    typedef CameraRigBehaviour *Type;
};
template <> struct ChunkRecord<8>
{
    typedef ChunkRecord8 *Type;
};

template <int N> class ChunkPool
{
  public:
    ChunkPool(unsigned int count);
    ~ChunkPool();
    bool Grow(unsigned int count);
    void Release(typename ChunkRecord<N>::Type *value);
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
