// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0043C3A0.h"

struct Payload
{
    void Destroy();
    void Free(void *p, int unused);
};
struct FeslGroupNode
{
    FeslGroupNode *next;
    int unk4;
    Payload payload;
    int pad[29];
};
struct List : FeslGroupNode
{
    void FUN_0043A8C0();
};

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
__forceinline AttributedRecord::~AttributedRecord()
{
}
__forceinline AchievementDefinitionEntry::~AchievementDefinitionEntry()
{
}
} // namespace Fesl

struct FeslRecord
{
    eastl::string key;
    Fesl::AchievementDefinitionEntry value;
};

// From src/ThirdParty_Fesl/0x0043A8C0_FUN_0043A8C0.cpp
// Walks the linked list, cleans up each payload, and frees each node.
// FUNCTION: 0x0043A8C0
void List::FUN_0043A8C0()
{
    FeslGroupNode *node = next;
    FeslGroupNode *current;
    while (node != this)
    {
        current = node;
        node = current->next;
        current->payload.Destroy();
        payload.Free(current, 0x80);
    }
}

// From src/ThirdParty_Fesl/0x0043B2C0_FUN_0043B2C0.cpp
// Destroys a range of records and releases their buffers.
// FUNCTION: 0x0043B2C0
void __stdcall FUN_0043B2C0(FeslRecord *first, FeslRecord *last)
{
    for (; first < last; ++first)
        first->~FeslRecord();
}
