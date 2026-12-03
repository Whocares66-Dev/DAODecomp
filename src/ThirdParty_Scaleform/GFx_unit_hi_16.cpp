// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"
#include <windows.h>

struct GFxTextStyleKeyBuf
{
    GFxTextStyleKey::KeyType Type;
    LONG *pData;
    UPInt HashValue;

    GFxTextStyleKeyBuf *Init(GFxTextStyleKey::KeyType type, GFxString val); // 0x009A90C0
};

struct GFxTextStyleLookupEntry
{
    GFxTextStyleKey::KeyType Type;
    LONG *pData;
    UPInt HashValue;
    GFxTextStyle *Value;
    SPInt NextInChain;
};

struct GFxTextStyleLookupData
{
    SPInt EntryCount;
    UPInt SizeMask;
    SPInt FirstNextInChain;
    GFxTextStyleLookupEntry Entries[1];
};

struct GFxTextStyleLookupTable
{
    GFxTextStyleLookupData *pTable;
    SPInt FindIndexCore(const GFxTextStyleKeyBuf &key, UPInt index) const; // 0x009AA900
    const GFxTextStyle *GetStyleByString(GFxTextStyleKey::KeyType type, const GFxString &name) const;
};

// Looks up a style by type and string name in the style hash table.
// From src/ThirdParty_Scaleform/0x009ABC60_FUN_009ABC60.cpp
// FUNCTION: 0x009ABC60
const GFxTextStyle *GFxTextStyleLookupTable::GetStyleByString(GFxTextStyleKey::KeyType type,
                                                              const GFxString &name) const
{
    GFxTextStyleKeyBuf h;
    GFxTextStyleKeyBuf *key = h.Init(type, name);
    GFxTextStyle *const *result;
    if (pTable)
    {
        UPInt hash = pTable->SizeMask & key->HashValue;
        SPInt index = FindIndexCore(*key, hash);
        if (index >= 0)
        {
            GFxTextStyleLookupEntry *e = &pTable->Entries[index];
            if (e)
            {
                result = &e->Value;
                goto done;
            }
        }
    }
    result = 0;
done:
    LONG *p = h.pData;
    if (InterlockedExchangeAdd(p + 2, -1) - 1 == 0)
        GMemory::Free(p);
    return result ? *result : 0;
}
