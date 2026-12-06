#include "PCH/CorePCH.h"
#include "ChunkPool.h"

template <> std::vector<void *>::~vector() throw();

template <> std::vector<unsigned int>::~vector() throw();

template <> void std::vector<void *>::push_back(void *const &);

template <> void std::vector<unsigned int>::resize(size_type);

template <> void std::vector<int>::resize(size_type);

template <> std::vector<void *>::size_type std::vector<void *>::size() const;

namespace
{
template <class T> __forceinline T *RecordAt(ECBase::ECDynArray<T> &records, unsigned int i)
{
    if (i < records.InlineSize())
        return &records.CheckedAt(i);
    return &ECBase::ECDynArray<T>::s_default;
}

} // namespace

// The 8-byte pool's (CCCreature::LockedQueue's base; ~ChunkPool<ChunkRecord8> 0x006AF790 calls ReleaseAll): the
// same bodies, emitted with the creature code.
// FUNCTION: 0x006AEC30
template <> void ChunkPool<ChunkRecord8>::Release(ChunkRecord8 **value)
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
template <> void ChunkPool<ChunkRecord8>::ReleaseAll()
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
