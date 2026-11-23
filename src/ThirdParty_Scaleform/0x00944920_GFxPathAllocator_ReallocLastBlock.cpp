#include "GFxPathAllocator.h"

// Shrinks the most recent block in place: when the block ends exactly where the last page's free space begins, the
// bytes it gives back become free again. Never moves anything, and always reports that nothing was moved.
// FUNCTION: 0x00944920
bool GFxPathAllocator::ReallocLastBlock(UByte* block, UInt32 oldSize, UInt32 newSize)
{
    if (newSize < oldSize && pLastPage && Holds(pLastPage, block))
    {
        UPInt offset = block - pLastPage->Buffer();
        if (pLastPage->PageSize - (offset + oldSize) == FreeBytes)
        {
            UPInt nowFree = pLastPage->PageSize - (offset + newSize);
            if (nowFree < 0x10000)
                FreeBytes = (UInt16)nowFree;
        }
    }
    return false;
}
