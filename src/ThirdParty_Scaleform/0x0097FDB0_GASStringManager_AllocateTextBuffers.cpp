#include "GASString.h"

// Adds a page of small text buffers to the free list. The page is aligned to 8 bytes inside a slightly larger
// allocation, which the page remembers so it can be freed.
// FUNCTION: 0x0097FDB0
void GASStringManager::AllocateTextBuffers()
{
    void* memory = GMemory::Alloc(sizeof(TextPage) + 8);
    TextPage* page = (TextPage*)(((UPInt)memory + 7) & ~(UPInt)7);
    if (!page)
        return;
    page->pMem = memory;
    page->pNext = pTextBufferPages;
    pTextBufferPages = page;
    for (UInt32 n = 0; n < TextPage::BufferCount; n++)
    {
        TextPage::Entry* entry = page->Entries + n;
        entry->pNextAlloc = pFreeTextBuffers;
        pFreeTextBuffers = entry;
    }
}
