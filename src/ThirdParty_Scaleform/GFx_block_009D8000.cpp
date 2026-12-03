// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"

extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)

void FUN_009D75A0();
void FUN_009D8570();

struct GFxU16HashEntry
{
    int Next;
    unsigned Hash;
    unsigned short Value;
};

struct GFxU16HashTableData
{
    unsigned Count, Mask;
    GFxU16HashEntry Entries[1];
};

class GFxU16HashTable
{
  public:
    GFxU16HashTableData *Table;
    void Insert(const unsigned short *value, unsigned hash);
    int FindIndex(short *key, int idx);
    void AddValue(const unsigned short *text);
};

// Inserts a two-byte value into a chained hash table.
// From src/ThirdParty_Scaleform/0x009D8080_FUN_009D8080.cpp
// FUNCTION: 0x009D8080
void GFxU16HashTable::Insert(const unsigned short *value, unsigned hash)
{
    if (!Table)
        ((void(__thiscall *)(GFxU16HashTable *, unsigned))FUN_009D8570)(this, 8);
    else if (Table->Count * 5 > Table->Mask * 4 + 4)
        ((void(__thiscall *)(GFxU16HashTable *, unsigned))FUN_009D8570)(this, Table->Mask * 2 + 2);
    GFxU16HashTableData *header = Table;
    unsigned index = (volatile unsigned &)hash;
    index &= header->Mask;
    _WriteBarrier();
    ++header->Count;
    GFxU16HashTableData *t = Table;
    GFxU16HashEntry *entry = &t->Entries[index];
    int next = entry->Next;
    if (next == -2)
    {
        entry->Next = -1;
        entry->Value = *value;
        entry->Hash = index;
        return;
    }
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->Mask;
    } while (t->Entries[freeIndex].Next != -2);
    GFxU16HashEntry *freeEntry = &t->Entries[freeIndex];
    if (entry->Hash == index)
    {
        if (freeEntry)
        {
            freeEntry->Next = next;
            freeEntry->Hash = entry->Hash;
            freeEntry->Value = entry->Value;
        }
        entry->Value = *value;
        entry->Next = freeIndex;
        entry->Hash = index;
    }
    else
    {
        GFxU16HashEntry *prev = &t->Entries[entry->Hash];
        while (prev->Next != (int)index)
            prev = &t->Entries[prev->Next];
        if (freeEntry)
        {
            freeEntry->Next = next;
            freeEntry->Hash = entry->Hash;
            freeEntry->Value = entry->Value;
        }
        prev->Next = freeIndex;
        entry->Value = *value;
        entry->Next = -1;
        entry->Hash = index;
    }
}

// Hash-table lookup: walks the chain of entries starting at slot idx.
// From src/ThirdParty_Scaleform/0x009D8190_FUN_009D8190.cpp
// FUNCTION: 0x009D8190
int GFxU16HashTable::FindIndex(short *key, int idx)
{
    int cur = idx;
    GFxU16HashEntry *e = &Table->Entries[idx];
    if (e->Next == -2 || (int)e->Hash != idx)
    {
        return -1;
    }
    while ((int)e->Hash != idx || (short)e->Value != *key)
    {
        cur = e->Next;
        if (cur == -1)
        {
            return -1;
        }
        e = &Table->Entries[cur];
    }
    return cur;
}

// From src/ThirdParty_Scaleform/0x009D81E0_FUN_009D81E0.cpp
// FUNCTION: 0x009D81E0
UPInt GFxFontCompactor::computeGlyphHash(UInt pos) const
{
    UPInt result = 0;
    UInt end = ((UInt(__thiscall *)(const GFxFontCompactor *, UInt))FUN_009D75A0)(this, pos);
    if (pos < end)
    {
        do
        {
            result = (UPInt)(*Decoder.Data)[pos] ^ (result * 33);
            ++pos;
        } while (pos < end);
    }
    return result;
}

// Compares two compacted glyph ranges in paged byte arrays.
// From src/ThirdParty_Scaleform/0x009D8230_FUN_009D8230.cpp
// FUNCTION: 0x009D8230
bool GFxFontCompactor::glyphsEqual(UInt pos1, const GFxFontCompactor *p2, UInt pos2) const
{
    UInt start = pos1;
    UInt end = ((UInt(__thiscall *)(const GFxFontCompactor *, UInt))FUN_009D75A0)(this, start);
    UInt otherEnd = ((UInt(__thiscall *)(const GFxFontCompactor *, UInt))FUN_009D75A0)(p2, pos2);
    if (end - start != otherEnd - pos2)
        return false;
    if (start < end)
    {
        do
        {
            if ((*Decoder.Data)[start] != (*p2->Decoder.Data)[pos2])
                return false;
            ++start;
            ++pos2;
        } while (start < end);
    }
    return true;
}

// Writes three 16-bit font metric values into paged storage at FontStartPos.
// From src/ThirdParty_Scaleform/0x009D82D0_FUN_009D82D0.cpp
// FUNCTION: 0x009D82D0
void GFxFontCompactor::SetFontMetrics(int ascent, int descent, int leading)
{
    UInt pos = FontStartPos + 4;
    (*Encoder.Data)[pos] = UByte(ascent);
    ++pos;
    (*Encoder.Data)[pos] = UByte(ascent >> 8);
    pos = FontStartPos + 6;
    (*Encoder.Data)[pos] = UByte(descent);
    ++pos;
    (*Encoder.Data)[pos] = UByte(descent >> 8);
    pos = FontStartPos + 8;
    (*Encoder.Data)[pos] = UByte(leading);
    ++pos;
    (*Encoder.Data)[pos] = UByte(leading >> 8);
}

// Hashes two bytes in reverse order and inserts into the U16 hash table.
// From src/ThirdParty_Scaleform/0x009D83A0_FUN_009D83A0.cpp
// FUNCTION: 0x009D83A0
void GFxU16HashTable::AddValue(const unsigned short *text)
{
    unsigned i = 2;
    unsigned hash = 0x1505;
    do
    {
        hash = hash * 0x1003f + ((const unsigned char *)text)[--i];
    } while ((unsigned)i > 0);
    Insert(text, hash);
}
