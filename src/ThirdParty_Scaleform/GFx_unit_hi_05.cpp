// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"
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
    SPInt EntryCount;
    UPInt SizeMask;
    GFxTextStyleHashEntry Entries[1];
};

void __fastcall FUN_009A9CB0(int *);
GFxTextStyleHashEntry *__fastcall FUN_009A9CE0(GFxTextStyleHashEntry *, void *, const GFxTextStyleHashEntry *);

// Removes a matching style key from the style hash table.
// From src/ThirdParty_Scaleform/0x009AAE40_FUN_009AAE40.cpp
// FUNCTION: 0x009AAE40
void __fastcall FUN_009AAE40(GFxTextStyleHashTableData **self, void *, const GFxTextStyleKey *key)
{
    GFxTextStyleHashTableData *t = *self;
    if (!t)
        return;
    UPInt index = key->HashValue & t->SizeMask;
    UPInt current = index;
    GFxTextStyleHashEntry *v = &t->Entries[current];
    if (v->NextInChain == -2 || (v->Key.HashValue & t->SizeMask) != current)
        return;
    volatile UPInt original = current;
    UPInt prev = (UPInt)-1;
    while ((*(volatile UPInt *)&t->SizeMask & v->Key.HashValue) != *(UPInt *)&original || !v->Key.Equals(*key))
    {
        prev = current;
        current = (UPInt)v->NextInChain;
        if (current == (UPInt)-1)
            return;
        t = *self;
        v = &t->Entries[current];
    }
    if (*(UPInt *)&original == current)
    {
        if (v->NextInChain != -1)
        {
            GFxTextStyleHashEntry *next = &(*self)->Entries[v->NextInChain];
            FUN_009A9CB0((int *)v);
            ((GFxTextStyleHashEntry * (__thiscall *)(GFxTextStyleHashEntry *, const GFxTextStyleHashEntry *))
                 FUN_009A9CE0)(v, next);
            v = next;
        }
    }
    else
    {
        (*self)->Entries[prev].NextInChain = v->NextInChain;
    }
    FUN_009A9CB0((int *)v);
    --(*self)->EntryCount;
}

extern bool GFxPairLess(const GFxFontCompactor::KerningPairType &a, const GFxFontCompactor::KerningPairType &b);

// Serializes the glyph info table and sorted kerning table at the end of a compacted font.
// From src/ThirdParty_Scaleform/0x009DA220_FUN_009DA220.cpp
// FUNCTION: 0x009DA220
void GFxFontCompactor::EndFont()
{
    UInt i;
    for (i = 0; i < GlyphInfoTable.size(); ++i)
    {
        const GlyphInfoType &gi = GlyphInfoTable[i];
        UInt a = gi.GlyphCode;
        Encoder.WriteChar(UByte(a));
        a >>= 8;
        Encoder.WriteChar(UByte(a));
        SInt b = (SInt16)gi.AdvanceX;
        Encoder.WriteChar(UByte(b));
        b >>= 8;
        Encoder.WriteChar(UByte(b));
        Encoder.WriteUInt32fixlen(gi.GlobalOffset);
    }
    GAlg::QuickSort(KerningTable, GFxPairLess);
    Encoder.WriteUInt30(KerningTable.size());
    for (i = 0; i < KerningTable.size(); ++i)
    {
        const KerningPairType &kp = KerningTable[i];
        UInt a = kp.Char1;
        Encoder.WriteChar(UByte(a));
        a >>= 8;
        Encoder.WriteChar(UByte(a));
        UInt b = kp.Char2;
        Encoder.WriteChar(UByte(b));
        b >>= 8;
        Encoder.WriteChar(UByte(b));
        SInt c = kp.Adjustment;
        Encoder.WriteChar(UByte(c));
        c >>= 8;
        Encoder.WriteChar(UByte(c));
    }
}
