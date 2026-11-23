#include "GASString.h"

// Adds a page of string nodes: each starts empty, already owned by this manager, on the free list.
// FUNCTION: 0x0097FD70
void GASStringManager::AllocateStringNodes()
{
    StringNodePage* page = (StringNodePage*)GMemory::Alloc(sizeof(StringNodePage));
    if (!page)
        return;
    page->pNext = pStringNodePages;
    pStringNodePages = page;
    for (UInt32 n = 0; n < StringNodePage::NodeCount; n++)
    {
        GASStringNode* node = &page->Nodes[n];
        node->pData = 0;
        node->pManager = this;
        node->pNextAlloc = pFreeStringNodes;
        pFreeStringNodes = node;
    }
}
