#include "gfx/Text/GFxStyleSheet.h"

struct GFxTextStyleKeyCompare : public GFxTextStyleKey
{
    bool Equals(const GFxTextStyleKey &other) const;
};

struct GFxTextStyleHashEntry
{
    SPInt NextInChain;
    GFxTextStyleKeyCompare Key;
    GFxTextStyle *Value;
};

struct GFxTextStyleHashTableData
{
    UPInt EntryCount;
    volatile UPInt SizeMask;
    GFxTextStyleHashEntry Entries[1];
};

struct GFxTextStyleHashTable
{
    GFxTextStyleHashTableData *pTable;
    SPInt FindIndexCore(const GFxTextStyleKey &key, UPInt index) const;
};

// From src/ThirdParty_Scaleform/0x009AA900_FUN_009AA900.cpp
// FUNCTION: 0x009AA900
SPInt GFxTextStyleHashTable::FindIndexCore(const GFxTextStyleKey &key, UPInt index) const
{
    GFxTextStyleHashTableData *d = pTable;
    GFxTextStyleHashEntry *e = &d->Entries[index];
    UPInt current = index;
    if (e->NextInChain != -2 && (d->SizeMask & e->Key.HashValue) == index)
    {
        do
        {
            if ((d->SizeMask & e->Key.HashValue) == index && e->Key.Equals(key))
                return (SPInt)current;
            current = (UPInt)e->NextInChain;
            if (current == (UPInt)-1)
                break;
            d = pTable;
            e = &d->Entries[current];
        } while (true);
    }
    return -1;
}
