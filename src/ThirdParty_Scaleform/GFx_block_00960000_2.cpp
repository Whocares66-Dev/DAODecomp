#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <intrin.h>
#include <string.h>

struct Bits
{
    unsigned a : 1;
    unsigned b : 1;
};
void __fastcall FUN_00985F50(unsigned *, void *, unsigned);
// Resizes the allocation when its requested size leaves the permitted range.

class Reader
{
  public:
    unsigned GetByte(unsigned index) const;
};
class PagedByteReader
{
  public:
    unsigned unk0;
    unsigned unk4;
    short unk8, unkA, unkC, unkE;
    int unk10[6];
    void SetDword_0x0(unsigned);
    void FUN_0095F1A0(unsigned);
};
typedef struct
{
  public:
    char pad0[16];
    Reader reader;
    unsigned unk14;
    unsigned unk18;
    float FUN_00960770(int index);
} UnknownContext;
// Calculates the vertical extent of a decoded record.

// Hash-table lookup front end: hashes the 4 key bytes (djb-style), masks with
// the table's mask and calls the bucket search.

struct DAOHashTable
{
    int unk0;
    unsigned mask; // +4
};

class DAOHashOwner
{
  public:
    DAOHashTable *table; // +0

    int FUN_009617F0(const unsigned char *key, unsigned bucket);
    int Lookup(const unsigned char *key);
};

#pragma intrinsic(_ReadWriteBarrier)

struct Pair
{
    unsigned key;
    float value;
};

struct HashObject
{
    unsigned next;
    Pair pair;
    unsigned FUN_00961670(unsigned mask);
};

struct Table
{
    unsigned count;
    unsigned mask;
    HashObject entries[1];
};

struct Holder
{
    Table *table;
    void FUN_009616A0(unsigned capacity);
    void FUN_00961F30(const Pair &pair, unsigned hash);
};

// Inserts a key and value, relocating an occupied entry and repairing its
// collision chain.

typedef struct
{
    char pad0[0x20];
    bool unk20;
    void *unk24;
    void FUN_00963930(void *);
} ScaleformObject;
// Adds an item, converting a single item into an array when necessary.

// From src/ThirdParty_Scaleform/0x00960770_FUN_00960770.cpp
// FUNCTION: 0x00960770
float UnknownContext::FUN_00960770(int index)
{
    PagedByteReader local;
    local.SetDword_0x0(*(unsigned *)&reader);
    local.FUN_0095F1A0(reader.GetByte(unk18 + 4 + index * 8));
    if (local.unk8 < local.unkC)
    {
        if (local.unkA < local.unkE)
            goto done;
    }
    local.unkA = local.unkE = 0;
done:
    return (float)(local.unkE - local.unkA);
}

// From src/ThirdParty_Scaleform/0x00963930_FUN_00963930.cpp
// FUNCTION: 0x00963930
void ScaleformObject::FUN_00963930(void *item)
{
    void *old = unk24;
    if (old)
    {
        if (!unk20)
        {
            GArrayDataBase<void *> *a = new GArrayDataBase<void *>;
            unk24 = a;
            if (!a)
                return;
            unsigned n = a->Size + 1;
            a->Resize(n);
            a->Data[n - 1] = old;
            unk20 = true;
        }
        GArrayDataBase<void *> *a = (GArrayDataBase<void *> *)unk24;
        unsigned n = a->Size + 1;
        a->Resize(n);
        a->Data[n - 1] = item;
    }
    else
        unk24 = item;
}
