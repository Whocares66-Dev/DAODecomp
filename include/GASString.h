#pragma once
#include "GTypes.h"
#include "GMemory.h"

class GASStringManager;

// One interned ActionScript string: shared by every GASString with the same text.
struct GASStringNode
{
    const char* pData;              // +0x0
    GASStringManager* pManager;     // +0x4
    union
    {
        GASStringNode* pNextAlloc;  // +0x8  in the manager's free list
        GASStringNode* pLower;      // +0x8  the lower-case twin, once made
    };
    UInt32 RefCount;                // +0xC
    UInt32 HashFlags;               // +0x10
    UInt32 Size;                    // +0x14
};

// Owns the string nodes and the small text buffers they point into, both allocated a page at a time.
class GASStringManager
{
    struct NodeSet { void* pTable; };

    struct StringNodePage
    {
        enum { NodeCount = 127 };
        GASStringNode Nodes[NodeCount];     // +0x0
        StringNodePage* pNext;              // +0xBE8
    };

    struct TextPage
    {
        enum { BufferSize = 12, BufferCount = 168 };
        union Entry
        {
            Entry* pNextAlloc;
            char Buffer[BufferSize];
        };
        Entry Entries[BufferCount];         // +0x0
        TextPage* pNext;                    // +0x7E0
        void* pMem;                         // +0x7E4  the allocation, before aligning to 8
    };

    NodeSet StringSet;                      // +0x0
    GASStringNode* pFreeStringNodes;        // +0x4
    StringNodePage* pStringNodePages;       // +0x8
    TextPage::Entry* pFreeTextBuffers;      // +0xC
    TextPage* pTextBufferPages;             // +0x10

    void AllocateStringNodes();             // 0x0097FD70
    void AllocateTextBuffers();             // 0x0097FDB0
};
