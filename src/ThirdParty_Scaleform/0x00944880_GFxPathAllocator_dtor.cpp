#include "GFxPathAllocator.h"

// Frees every page of the chain.
// FUNCTION: 0x00944880
GFxPathAllocator::~GFxPathAllocator()
{
    Page* page = pFirstPage;
    while (page)
    {
        Page* following = page->pNext;
        GMemory::Free(page);
        page = following;
    }
}
