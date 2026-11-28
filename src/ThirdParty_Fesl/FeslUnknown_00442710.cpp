// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00442710.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "Fesl/FeslUnknown_00443450.h"
#include <intrin.h>
#include <new>
#include <string.h>

void *FUN_0041E210(unsigned size);

namespace Fesl
{

// FUNCTION: 0x00442580
void FeslUnknown_00442710::FUN_00442580(const char *source, unsigned __int64 id)
{
    char *name = unk34;
    if (!source)
        *name = 0;
    else
        strncpy(name, source, 0x80);
    _ReadWriteBarrier();
    unkB8 = id;
}

// FUNCTION: 0x00442710
FeslUnknown_0041E270 *FeslUnknown_00442710::FUN_00442710(__int64 id)
{
    FeslUnknown_0041E270 *result = 0;
    if (id <= 0)
        return result;
    FeslUnknown_00422490 *node = unk18;
    while (node && !result)
    {
        FeslUnknown_0041E270 *entry = 0;
        if (node)
        {
            entry = static_cast<FeslUnknown_0041E270 *>(node->GetValue());
            node = node->next;
        }
        if (entry->GetUnk88() == static_cast<unsigned __int64>(id))
            result = entry;
    }
    return result;
}

// FUNCTION: 0x00442770
FeslUnknown_0041E270 *FeslUnknown_00442710::FUN_00442770(const char *name)
{
    FeslUnknown_0041E270 *result = 0;
    if (!name || !*name)
        return 0;
    FeslUnknown_00422490 *node = unk18;
    if (node)
    {
        FeslUnknown_00422490 *current = node;
        while (current && !result)
        {
            FeslUnknown_0041E270 *entry = 0;
            if (current)
            {
                entry = static_cast<FeslUnknown_0041E270 *>(current->GetValue());
                current = current->next;
            }
            if (strcmp(entry->GetUnk04(), name) == 0)
                result = entry;
        }
    }
    return result;
}

// FUNCTION: 0x00442810
FeslUnknown_0041E270 *FeslUnknown_00442710::FUN_00442810(const unsigned *key)
{
    FeslUnknown_0041E270 *result = 0;
    if (!key)
        return 0;
    FeslUnknown_00422490 *node = unk18;
    while (node && !result)
    {
        FeslUnknown_0041E270 *entry = 0;
        if (node)
        {
            entry = static_cast<FeslUnknown_0041E270 *>(node->GetValue());
            node = node->next;
        }
        unsigned words[2];
        entry->FUN_00420B40(words);
        if ((words[1] | words[0]) && words[0] == key[0] && words[1] == key[1])
            result = entry;
    }
    return result;
}

// FUNCTION: 0x004431A0
void *FeslUnknown_00442710::FUN_004431A0()
{
    return unk30;
}

// FUNCTION: 0x004431B0
void FeslUnknown_00442710::vf38(int a, int b, int c)
{
    vf34(a, b, 0, c);
}

// FUNCTION: 0x004431D0
void FeslUnknown_00442710::vf40(int a, int b, int c)
{
    vf3C(a, b, 0, c);
}

// FUNCTION: 0x004431F0
char *FeslUnknown_00442710::FUN_004431F0()
{
    return unk34;
}

// FUNCTION: 0x00443200
__int64 FeslUnknown_00442710::vf30()
{
    return unkB8;
}

} // namespace Fesl

// FUNCTION: 0x00443550
Fesl::FeslUnknown_00442710 *FUN_00443550(Fesl::FeslUnknown_0042F830 *hub)
{
    void *memory = FUN_0041E210(sizeof(Fesl::FeslUnknown_00442710));
    if (memory)
        return new (memory) Fesl::FeslUnknown_00442710(hub);
    return 0;
}

namespace Fesl
{

// FUNCTION: 0x00443790
void FeslUnknown_00442710::vf10(FeslUnknown_004424B0 *value, FeslUnknown_0041E270 *entry)
{
    if (value->unk10 >= 0x10000)
        FUN_004432C0(value, entry);
}

// FUNCTION: 0x004437C0
void FeslUnknown_00442710::FUN_004437C0(FeslUnknown_004424B0 *value, __int64 id, const char *name)
{
    FUN_00443630(value, id, name);
    _ReadWriteBarrier();
}

// Searches the user list for a matching user and key.
// FUNCTION: 0x004437E0
bool FeslUnknown_00442710::vf14(const FeslUnknown_004424B0 *key, const FeslUnknown_0041E270 *user)
{
    if (user && key)
    {
        FeslUnknown_004422B0 visited((FeslUnknown_0041CE70("EASTL set")));
        FeslUnknown_00422490 *node = unk18;
        while (node)
        {
            FeslUnknown_00443450 *entry = 0;
            if (node)
            {
                entry = static_cast<FeslUnknown_00443450 *>(node->GetValue());
                node = node->next;
            }
            if (user == &entry->user)
            {
                FeslUnknown_00442250 keys(entry->keys);
                FeslUnknown_00442250::Iterator found = keys.FUN_00442250(*key);
                if (found.node != keys.EndNode())
                    return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x00443AC0
FeslUnknown_0041E270 *FeslUnknown_00442710::vf0C(FeslUnknown_004424B0 *value, __int64 id, const char *name)
{
    if (value->unk10 >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

// FUNCTION: 0x00443B00
FeslUnknown_0041E270 *FeslUnknown_00442710::vf08(FeslUnknown_004424B0 *value, __int64 id, const char *name,
                                                 __int64 unused)
{
    if (value->unk10 >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

// FUNCTION: 0x00443B40
FeslUnknown_0041E270 *FeslUnknown_00442710::vf04(FeslUnknown_004424B0 *value, __int64 id, const char *name,
                                                 float unused)
{
    if (value->unk10 >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

} // namespace Fesl
