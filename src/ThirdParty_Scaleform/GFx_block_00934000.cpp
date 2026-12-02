#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#include <intrin.h>
#include "GASFnCall.h"       // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)

#pragma intrinsic(_ReadWriteBarrier)

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned packedCapacity;
    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned mode = packedCapacity >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            if (mode & 1)
                return;
        }
        (volatile unsigned &)packedCapacity = packedCapacity & 0xc0000000;
        T *ptr = (T *volatile &)data;
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
    void FUN_00985F50(unsigned);
    void FUN_00934B50(unsigned);
};
// Resizes a 12-byte element array and initializes new elements.

// Drops this holder's reference to its target; the last drop calls the target's
// FUN_009802B0. Stores -2 into the state word at +0.

class RefTarget
{
  public:
    char pad0[0xc];
    int refCount;        // +0xc
    void FUN_009802B0(); // called with the target as this (ecx)
};

class RefSub
{
  public:
    void FUN_00980BF0(); // sub-object at +8 of RefHolder, passed as this
};

class RefHolder
{
  public:
    int state;         // +0
    RefTarget *target; // +4
    RefSub sub;        // +8
    void Release();
};

struct HNode
{
    int pad[4];
    unsigned hash;
};
struct HEntry
{
    int next;
    HNode *key;
    int pad[4];
};
struct HTable
{
    int unk0;
    unsigned mask;
    HEntry entries[1];
};

struct HashSet
{
    HTable *table;
    unsigned FindIndex(HNode *const *key, unsigned index);
};

// Looks up a key in a chained hash table; returns the entry index or -1.

#pragma intrinsic(_ReadWriteBarrier)
bool __cdecl FUN_00934040(GASValue *, GASValue *, void *, int *, int, unsigned, int);
// Forwards a call with the stack's current argument count.

struct Record
{
    unsigned value;
    unsigned char flag0, flag1;
    char pad6[2];
    float first, second, third, fourth, fifth, sixth;
};
struct Destination
{
    char pad0[0x9f4];
    unsigned value;
    unsigned char flag0, flag1;
    char pad9fa[2];
    float first, second, third, fourth, fifth, sixth;
    void Copy(const Record &src);
};

struct Node;
struct NodeOps
{
    void(__fastcall *addRef)(Node *);
    void(__fastcall *release)(Node *, int);
};
struct Node
{
    int unk0;
    int unk4;
    NodeOps *ops;
};
struct Elem
{
    Node *node;
    char flag;
    int value;
};
struct ElemArray
{
    Elem *data;
    unsigned size;
    void FUN_00934BF0(unsigned n);
    void Assign(const ElemArray &other);
};

// Copy-assigns an array of ref-counted elements.

// Stand-in for the container at +0xb4: data pointer at +0, count at +4. Entries
// are 12 bytes.
class EntryList
{
  public:
    char *data; // +0
    int count;  // +4
    void FUN_00934B50(int index);
};

// Stand-in owner; the list sits at +0xb4.
class Owner
{
  public:
    char pad0[0xb4];
    EntryList list;
    void FUN_00936110(unsigned param1, int *param2);
};

struct Table
{
    int count;
    unsigned mask;
    Math::VectorUA4f entries[1];
};
struct HashTable
{
    Table *table;
    void FUN_009364A0(const unsigned *key);
};
// Removes a key from the chained hash table.

struct Buffer
{
    unsigned *data;
    void FUN_00936340(int value);
    void FUN_00936610();
};

// Allocates an initial buffer or adjusts its size based on its header counts.

struct Item
{
    unsigned char type;
    void FUN_00983360();
};
struct FUN_00936CD0_Class
{
    Item *current;
    Item *end;
    void FUN_00926290();
    void FUN_00936CD0(unsigned count);
};
// Removes entries from the current stack.

// From src/ThirdParty_Scaleform/0x009351F0_FUN_009351F0.cpp
// FUNCTION: 0x009351F0
void FUN_009351F0(void *a, void *b, void *c, int *p)
{
    unsigned count = ((p[2] - p[3]) >> 4) + (p[7] << 5) - 32;
    _ReadWriteBarrier();
    FUN_00934040((GASValue *)a, (GASValue *)b, c, p, 0, count + 1, 0);
}

// From src/ThirdParty_Scaleform/0x009364A0_FUN_009364A0.cpp
// FUNCTION: 0x009364A0
void HashTable::FUN_009364A0(const unsigned *key)
{
    Table *t = table;
    if (!t)
        return;
    unsigned mask = t->mask;
    unsigned hash = *key;
    unsigned current = hash & mask;

    Math::VectorUA4f *entry = &t->entries[current];
    if (reinterpret_cast<int &>(entry->x) == -2 || (reinterpret_cast<int &>(entry->y) & mask) != current)
        return;
    unsigned index = current;
    int previous = -1;

    while ((reinterpret_cast<int &>(entry->y) & mask) != index || reinterpret_cast<int &>(entry->y) != hash)
    {
        previous = current;
        current = reinterpret_cast<int &>(entry->x);
        if (current == -1)
            return;
        entry = &t->entries[current];
    }
    if (index == current)
    {
        if (reinterpret_cast<int &>(entry->x) != -1)
        {
            Math::VectorUA4f *src = &t->entries[reinterpret_cast<int &>(entry->x)];
            reinterpret_cast<int &>(entry->x) = -2;
            entry->VectorUA4f::VectorUA4f(src);
            entry = src;
        }
    }
    else
    {
        reinterpret_cast<int &>(t->entries[previous].x) = reinterpret_cast<int &>(entry->x);
    }
    reinterpret_cast<int &>(entry->x) = -2;
    --table->count;
}

// From src/ThirdParty_Scaleform/0x00936610_FUN_00936610.cpp
// FUNCTION: 0x00936610
void Buffer::FUN_00936610()
{
    unsigned *p = data;
    if (p == 0)
    {
        FUN_00936340(8);
        return;
    }
    if (p[0] * 5U > p[1] * 4U + 4U)
    {
        FUN_00936340(((volatile unsigned *)p)[1] * 2 + 2);
    }
}
