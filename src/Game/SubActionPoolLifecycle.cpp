#include "PCH/GamePCH.h"
#include "StatsFloaty.h"
#include "GUI/FloatyPool.h"
#include "SubActionPool.h"

// ~SubActionPool 0x007A7840 tears both arrays down through ECDynArray.h's
// out-of-line destructor, which folds with vector::_Tidy (0x0046C760, one body
// across pointer types).
template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"

// FUNCTION: 0x007A73F0
template <> void ChunkPool<SubAction>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            SubAction **ref;
            if (i < records.Count())
            {
                ref = records.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<SubAction *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

// From src/Game/0x007A7840_SubActionPool_SubActionPool.cpp
// FUNCTION: 0x007A7840
template <> ChunkPool<SubAction>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int> *)this)->size() > 0)
    {
        do
        {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < ((std::vector<unsigned int> *)this)->size());
    }
}

// From src/Game/0x007A98C0_SubActionPool_SubActionPool.cpp
// FUNCTION: 0x007A98C0
template <> ChunkPool<SubAction>::ChunkPool(unsigned int count) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}
