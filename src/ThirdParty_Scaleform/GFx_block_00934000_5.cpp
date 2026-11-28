#include "gfx/GMemory.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct Node;
struct NodeOps
{
    void(__fastcall *addRef)(Node *);
    void(__fastcall *release)(Node *, int);
};
struct Node
{
    int unk0, unk4;
    NodeOps *ops;
};
struct Entry
{
    Node *node;
    char flag;
    int value;

    __forceinline Entry() : node(0), value(0)
    {
        flag = 0;
    }
    __forceinline ~Entry()
    {
        if (node)
            node->ops->release(node, 0);
    }
};

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned packedCapacity;

    void FUN_00985F50(unsigned requested);
    void FUN_00934BF0(unsigned count);

    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned mode = packedCapacity >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
            {
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            }
            if (mode & 1)
                return;
        }
        static_cast<volatile unsigned &>(packedCapacity) = packedCapacity & 0xc0000000;
        T *ptr = static_cast<T *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
};

// Resizes the array, releasing removed references and default-constructing new
// entries.

class GASEnvironment;
class RefObj
{
  public:
    char *text;
    int pad[2];
    int refs;
    int pad10;
    unsigned length;
    void FUN_009802B0() throw();
};
struct StringRef
{
    RefObj *p;
    ~StringRef() throw()
    {
        RefObj *tmp = p;
        if (--tmp->refs == 0)
            tmp->FUN_009802B0();
    }
};
class GASValue
{
  public:
    unsigned char tag;
    char pad[15];
    GASValue() : tag(0)
    {
    }
    void FUN_00983360();
    StringRef FUN_00983980(GASEnvironment *, int) const;
};
class RefThingCtor
{
  public:
    void *FUN_00983240(GASEnvironment *);
};
struct State
{
    char pad[24];
    GASEnvironment *env;
    char *FUN_00983430(unsigned);
};

void FUN_009351F0(void *, void *, void *, int *);
void FUN_00933BE0(State *, const char *, ...) throw();
struct Vtable
{
    void *pad[13];
    bool(__thiscall *call)(void *, void *, void *, GASValue *);
};
struct Object
{
    Vtable *vtable;
    __forceinline bool Invoke(void *p, char *n, GASValue &v)
    {
        return vtable->call(this, p, n + 0x140, &v);
    }
};
// Prints a value, invoking its formatter when applicable.

struct HashObject
{
    unsigned link, key, value;
    unsigned FUN_00961670(unsigned mask);
};

struct Table
{
    unsigned count, mask;
    HashObject entries[1];
};

struct Holder
{
    Table *table;
    void FUN_00935940(unsigned capacity);
    void FUN_009367C0(unsigned *data, unsigned hash);
};

// Inserts a key and value, relocating a colliding entry and repairing its
// chain.

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
int **__fastcall FUN_0090F280(int **);
class GASActionBufferData : public GRefCountBaseImpl
{
  public:
    int unk10, unk14, unk18;
    int *unk1C;
    virtual ~GASActionBufferData() throw();
    __forceinline GASActionBufferData() throw()
    {
        _ReadWriteBarrier();
        unk10 = 0;
        unk14 = 0;
        unk18 = 0;
        FUN_0090F280(&unk1C);
        SetRefCountMode(1);
    }
    void FUN_00936A50(void *);
};
struct ActionOwner
{
    int unk0;
    GASActionBufferData *unk4;
};
// Allocates and initializes action buffer data, replacing the previous buffer.

// From src/ThirdParty_Scaleform/0x00934BF0_FUN_00934BF0.cpp
// FUNCTION: 0x00934BF0
template <class T> void GArrayDataBase<T>::FUN_00934BF0(unsigned count)
{
    unsigned oldSize = size;
    size = count;
    for (unsigned i = count; i < oldSize; ++i)
    {
        data[i].~T();
    }

    unsigned packed = packedCapacity;
    unsigned capacity = packed & 0x3fffffff;
    if (!count)
    {
        ReserveZero(count);
    }
    else if (size > capacity || size <= (capacity >> 1))
    {
        FUN_00985F50((size >> 2) + size);
    }

    for (unsigned i = oldSize; i < count; ++i)
    {
        new (data + i) T;
    }
}
template void GArrayDataBase<Entry>::FUN_00934BF0(unsigned);

// From src/ThirdParty_Scaleform/0x009352B0_FUN_009352B0.cpp
// FUNCTION: 0x009352B0
void FUN_009352B0(State *state)
{
    char buffer[2000];

    Object *object = (Object *)((RefThingCtor *)state->FUN_00983430(0))->FUN_00983240(state->env);
    if (object)
    {
        GASValue value;
        char *p = (char *)state->env + 0x78;
        if (object->Invoke(p, *(char **)p, value) && (value.tag == 8 || value.tag == 11))
        {
            GASValue result;
            FUN_009351F0(&value, &result, object, (int *)state->env);
            {
                StringRef str = result.FUN_00983980(state->env, -1);
                FUN_00933BE0(state, "%s\n", str.p->text);
            }
            if (result.tag >= 5)
                result.FUN_00983360();
            if (value.tag >= 5)
                value.FUN_00983360();
            return;
        }
        if (value.tag >= 5)
            value.FUN_00983360();
    }
    StringRef str = ((GASValue *)state->FUN_00983430(0))->FUN_00983980(state->env, -1);
    unsigned n = str.p->length < 2000 ? str.p->length : 1999;
    strncpy_s(buffer, 2000, str.p->text, n);
    buffer[n] = 0;
    for (char *p = buffer; *p; ++p)
        if (*p == '\r')
            *p = '\n';
    if (str.p->length < 2000)
        FUN_00933BE0(state, "%s\n", buffer);
    else
        FUN_00933BE0(state, "%s ...<truncated>\n", buffer);
}

// From src/ThirdParty_Scaleform/0x009367C0_FUN_009367C0.cpp
// FUNCTION: 0x009367C0
void Holder::FUN_009367C0(unsigned *data, unsigned hash)
{
    if (!table)
    {
        FUN_00935940(8);
    }
    else if (table->count * 5 > (table->mask + 1) * 4)
    {
        FUN_00935940((table->mask + 1) * 2);
    }

    Table *current = table;
    _ReadWriteBarrier();
    unsigned index = *(volatile unsigned *)&hash;
    index &= current->mask;
    ++current->count;

    Table *storage = table;
    unsigned link = *(volatile unsigned *)&storage->entries[index].link;
    HashObject *entry = &storage->entries[index];
    if (link == (unsigned)-2)
    {
        entry->link = -1;
        entry->key = data[0];
        entry->value = data[1];
        return;
    }

    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & storage->mask;
    } while (storage->entries[freeIndex].link != (unsigned)-2);

    HashObject *freeEntry = &storage->entries[freeIndex];
    unsigned mask = storage->mask;
    unsigned remaining = 4, occupantHash = 0x1505;
    do
    {
        occupantHash = occupantHash * 0x1003f + ((unsigned char *)&entry->key)[--remaining];
    } while (remaining > 0);

    if ((occupantHash & mask) == index)
    {
        if (freeEntry)
        {
            freeEntry->link = entry->link;
            unsigned key = *(volatile unsigned *)&entry->key;
            freeEntry->key = key;
            unsigned value = entry->value;
            freeEntry->value = value;
        }
        entry->key = data[0];
        entry->value = data[1];
        entry->link = freeIndex;
    }
    else
    {
        HashObject *previous = &storage->entries[entry->FUN_00961670(mask)];
        while (previous->link != index)
        {
            _ReadWriteBarrier();
            previous = &storage->entries[previous->link];
        }
        if (freeEntry)
        {
            freeEntry->link = entry->link;
            freeEntry->key = entry->key;
            freeEntry->value = entry->value;
        }
        previous->link = freeIndex;
        entry->key = data[0];
        entry->value = data[1];
        entry->link = -1;
    }
}

// From src/ThirdParty_Scaleform/0x00937ED0_FUN_00937ED0.cpp
// FUNCTION: 0x00937ED0
void __fastcall FUN_00937ED0(ActionOwner *owner, void *, void *arg)
{
    GASActionBufferData *p = (GASActionBufferData *)GMemory::Alloc(0x20);
    if (p)
    {
        GRefCountBaseImpl::InitNewRefCountMem(p);
        p = ::new (p) GASActionBufferData;
    }
    else
        p = 0;
    if (owner->unk4)
    {
        GRefCountBaseImpl *old = owner->unk4;
        ((void(__fastcall *)(void *, int))(*(void ***)((char *)old + 8))[1])(old, 0);
    }
    owner->unk4 = p;
    p->FUN_00936A50(arg);
}
