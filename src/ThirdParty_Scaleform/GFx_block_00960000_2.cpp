#include <intrin.h>
#include <string.h>

struct Bits
{
    unsigned a : 1;
    unsigned b : 1;
};
namespace GMemory
{
void __stdcall Free(void *);
}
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

namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned capacity;
    GArrayDataBase() : data(0), size(0), capacity(0)
    {
    }
    void *operator new(unsigned n)
    {
        return GMemory::Alloc(n);
    }
    void Resize(unsigned);
};
typedef struct
{
    char pad0[0x20];
    bool unk20;
    void *unk24;
    void FUN_00963930(void *);
} ScaleformObject;
// Adds an item, converting a single item into an array when necessary.

// From src/ThirdParty_Scaleform/0x00960650_FUN_00960650.cpp
// FUNCTION: 0x00960650
void __fastcall FUN_00960650(unsigned *self, void *, unsigned count)
{
    unsigned flags = ((volatile unsigned *)self)[2];
    unsigned capacity = flags & 0x3fffffff;
    self[1] = count;
    if (!count)
    {
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || capacity <= count) && !(mode & 1))
        {
            self[2] = flags & 0xc0000000;
            if (self[0])
                GMemory::Free((void *)self[0]);
            self[0] = 0;
        }
    }
    else if (count > capacity || count <= (capacity >>= 1))
    {
        FUN_00985F50(self, (void *)capacity, count + (count >> 2));
    }
}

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

// From src/ThirdParty_Scaleform/0x00961D70_FUN_00961D70.cpp
// FUNCTION: 0x00961D70
int DAOHashOwner::Lookup(const unsigned char *key)
{
    DAOHashTable *t = table;
    if (t == 0)
    {
        return -1;
    }
    unsigned i = 4;
    unsigned h = 0x1505;
    do
    {
        --i;
        h = h * 0x1003f + key[i];
    } while (i > 0);
    return FUN_009617F0(key, t->mask & h);
}

// From src/ThirdParty_Scaleform/0x00961F30_FUN_00961F30.cpp
// FUNCTION: 0x00961F30
void Holder::FUN_00961F30(const Pair &pair, unsigned hash)
{
    if (!table)
    {
        FUN_009616A0(8);
    }
    else if (table->count * 5 > table->mask * 4 + 4)
    {
        FUN_009616A0(table->mask * 2 + 2);
    }

    Table *current = (Table *volatile &)table;
    unsigned index = (volatile unsigned &)hash;
    index &= current->mask;
    ++current->count;

    Table *t = table;
    HashObject *entry = &t->entries[index];
    unsigned next = (volatile unsigned &)entry->next;
    if (next == 0xfffffffe)
    {
        entry->next = -1;
        entry->pair.key = pair.key;
        entry->pair.value = pair.value;
        return;
    }

    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);
    HashObject *freeEntry = &t->entries[freeIndex];

    unsigned mask = t->mask;
    unsigned i = sizeof(entry->pair.key);
    unsigned h = 0x1505;
    do
    {
        unsigned byte = reinterpret_cast<const unsigned char *>(&entry->pair.key)[i - 1];
        --i;
        h = h * 0x1003f + byte;
    } while (i > 0);

    if ((h & mask) == index)
    {
        if (freeEntry)
        {
            unsigned previous = entry->next;
            _ReadWriteBarrier();
            freeEntry->next = previous;
            unsigned key = entry->pair.key;
            _ReadWriteBarrier();
            freeEntry->pair.key = key;
            freeEntry->pair.value = entry->pair.value;
        }
        entry->pair = pair;
        entry->next = freeIndex;
    }
    else
    {
        unsigned other = entry->FUN_00961670(mask);
        HashObject *prev = &t->entries[other];
        while (prev->next != index)
        {
            prev = &t->entries[prev->next];
        }
        if (freeEntry)
        {
            memcpy(freeEntry, entry, 8);
            freeEntry->pair.value = entry->pair.value;
        }
        prev->next = freeIndex;
        entry->pair = pair;
        entry->next = -1;
    }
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
            unsigned n = a->size + 1;
            a->Resize(n);
            a->data[n - 1] = old;
            unk20 = true;
        }
        GArrayDataBase<void *> *a = (GArrayDataBase<void *> *)unk24;
        unsigned n = a->size + 1;
        a->Resize(n);
        a->data[n - 1] = item;
    }
    else
        unk24 = item;
}
