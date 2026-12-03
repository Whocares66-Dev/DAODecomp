// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxASString.h"
#include "gfx/GMemory.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct GFxKeyMapEntry
{
    UInt Next;
    UInt Flags;
    UInt Value;
    SInt16 Extra;
    SInt16 Pad;
    int Pad2[4];
};

struct GFxKeyMapHeader
{
    int Count;
    UInt Mask;
    GFxKeyMapEntry Entries[1];
};

struct GFxKeyMapKey
{
    UInt Flags;
    UInt Reserved;
    UInt Extra;
};

struct GFxKeyMapTable
{
    GFxKeyMapHeader *Header;
    UInt Find(GFxKeyMapKey **key, UInt index);
};

// Looks up a key in a bucket chain, comparing its tagged value and optional short payload.
// From src/ThirdParty_Scaleform/0x0097D960_FUN_0097D960.cpp
// FUNCTION: 0x0097D960
UInt GFxKeyMapTable::Find(GFxKeyMapKey **key, UInt index)
{
    UInt result = index;
    GFxKeyMapHeader *data = Header;
    GFxKeyMapEntry *entry = data->Entries + index;
    if (entry->Next != 0xfffffffe)
    {
        UInt mask = data->Mask;
        UInt value = entry->Value;
        if ((entry->Flags & 0x20000) != 0)
            value ^= (int)entry->Extra;
        if ((value & mask) == index)
        {
            for (;;)
            {
                value = entry->Value;
                if ((entry->Flags & 0x20000) != 0)
                    value ^= (int)entry->Extra;
                _ReadWriteBarrier();
                if ((value & mask) == index && entry->Flags == (*key)->Flags &&
                    ((entry->Flags & 0x20000) == 0 || entry->Extra == (SInt16)(*key)->Extra))
                    return result;
                result = entry->Next;
                if (result == 0xffffffff)
                    break;
                entry = data->Entries + result;
            }
        }
    }
    return (UInt)-1;
}

// From src/ThirdParty_Scaleform/0x0097EAA0_FUN_0097EAA0.cpp
// FUNCTION: 0x0097EAA0 GASStringHash<char>::get_CaseCheck
bool (GASStringHash<SByte>::*EmitGASStringHashGetCaseCheck)(const GASString &, SByte *,
                                                            bool) const = &GASStringHash<SByte>::get_CaseCheck;
