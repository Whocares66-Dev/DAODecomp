#include "gfx/GMemory.h"

struct Item;
struct RefObject
{
    void *unk0;
    void(__fastcall *Release)(Item *, int);
};

struct Item
{
    char pad0[8];
    RefObject *ref;
};

struct Entry
{
    Item *first;
    Item *second;
};

struct ArrayData
{
    Entry *data;
    unsigned size;
    unsigned packedCapacity;

    void FUN_00933B10(unsigned requested);
    void FUN_009A4940(unsigned count);

    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned flags = packedCapacity >> 30;
        if (flags)
        {
            if ((unsigned char)(flags >> 1) & 1)
            {
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            }
            if (flags & 1)
                return;
        }

        static_cast<volatile unsigned &>(packedCapacity) = packedCapacity & 0xc0000000;
        Entry *ptr = static_cast<Entry *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
};

// Resizes an array of paired references, releasing removed entries.
// From src/ThirdParty_Scaleform/0x009A4940_FUN_009A4940.cpp
// FUNCTION: 0x009A4940
void ArrayData::FUN_009A4940(unsigned count)
{
    unsigned oldSize = size;
    size = count;

    for (unsigned i = count; i < oldSize; ++i)
    {
        Entry *e = data + i;
        Item *second = e->second;
        if (second)
            second->ref->Release(second, 0);
        if (e->first)
            e->first->ref->Release(e->first, 0);
    }

    unsigned packed = packedCapacity;
    unsigned capacity = packed & 0x3fffffff;
    if (!count)
    {
        ReserveZero(count);
    }
    else if (size > capacity || size <= (capacity >> 1))
    {
        FUN_00933B10((size >> 2) + size);
    }

    for (unsigned j = oldSize; j < count; ++j)
    {
        Entry *e = data + j;
        if (e)
        {
            e->first = 0;
            e->second = 0;
        }
    }
}

#include "gfx/GRefCount.h"
#include <windows.h>
#include <string.h>
#include <new>
#include "GFxResource.h"
#undef LoadBitmap
void *FUN_00416D80(unsigned);
struct StringData
{
    unsigned length, capacity;
    volatile LONG refs;
    char text[1];
};
struct Object
{
    StringData *p;
    Object *FUN_0090F2A0(const char *);
    Object *FUN_0090FB90(Object *, unsigned, unsigned);
};
struct Obj
{
    StringData *p;
    void *FUN_0090FCC0(void *);
};
struct StringHolder
{
    StringData *p;
    bool FUN_0091F8C0(const char *);
};
struct Image;
struct Log;
struct Wrapper;
struct GFxHolder;
Wrapper *FUN_00914E70(const char *, Image *, Log *);
void FUN_00933510(GFxHolder *, const char *, ...);
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void *f3(int);
};
struct State
{
    char pad[16];
    Interface iface;
};
struct StatePtr
{
    State *p;
    __forceinline operator Interface *()
    {
        return p ? &p->iface : 0;
    }
};
struct Context
{
    char pad[0xc0];
    StatePtr state;
};
Context *__fastcall FUN_00930D10(char *);
struct Ref;
struct ReleaseInterface
{
    void *f0;
    void(__fastcall *f1)(Ref *, int);
};
struct Ref
{
    char pad[8];
    ReleaseInterface *iface;
};
struct ResourceProvider
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual GFxResource *f18();
};
struct Holder
{
    char pad[0x74];
    ResourceProvider *provider;
};
struct Binding
{
    GFxResource *resource;
    int other;
};
struct ResourceOwner : GFxResource
{
    bool FUN_0091AB00(Binding *, Object *);
};
struct GASBitmapData
{
    char pad[0x34];
    GASBitmapData(int) throw();
    void FUN_009A5020(int, GFxResource *);
    static GASBitmapData *LoadBitmap(Holder *, Obj *);
};

__forceinline void ReleaseStringData(StringData *data)
{
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
        GMemory::Free(data);
}

// Loads a bitmap through the image callback or looks up an exported bitmap by
// name.
// From src/ThirdParty_Scaleform/0x009A5610_FUN_009A5610.cpp
// FUNCTION: 0x009A5610
GASBitmapData *GASBitmapData::LoadBitmap(Holder *holder, Obj *name)
{
    GASBitmapData *volatile result = 0;
    ResourceOwner *owner = (ResourceOwner *)holder->provider->f18();
    if (owner)
    {
        ((GFxResource *)owner)->AddRef();
        const char *text = name->p->text;
        __declspec(align(2)) struct
        {
            bool image, match;
        } flags;
        flags.image = false;

        if (*text != 'i' && *text != 'I')
            goto Lookup;
        {
            Object lower;
            name->FUN_0090FCC0(&lower);
            Object prefix;
            Object *part = lower.FUN_0090FB90(&prefix, 0, 6);
            flags.match = strcmp(part->p->text, "img://") == 0;
            ReleaseStringData(prefix.p);
            if (!flags.match)
            {
                Object longPrefix;
                flags.match = ((StringHolder *)lower.FUN_0090FB90(&longPrefix, 0, 8))->FUN_0091F8C0("imgps://");
                ReleaseStringData(longPrefix.p);
            }
            if (flags.match)
                flags.image = true;
            ReleaseStringData(lower.p);
        }

        if (flags.image)
        {
            Context *context = FUN_00930D10((char *)holder);
            Interface *iface = context->state;
            Ref *log = (Ref *)iface->f3(4);
            Ref *loader = (Ref *)iface->f3(5);
            GFxResource *resource = (GFxResource *)FUN_00914E70(text, (Image *)loader, (Log *)log);
            if (loader)
                loader->iface->f1(loader, 0);
            if (log)
                log->iface->f1(log, 0);

            if (resource)
            {
                void *mem = GMemory::Alloc(sizeof(GASBitmapData));
                if (mem)
                {
                    ((int *)mem)[1] = 0x56471e89;
                    ((int *)mem)[2] = 0x9fe1234a;
                    result = new (mem) GASBitmapData((int)holder);
                }
                else
                {
                    result = 0;
                }
                result->FUN_009A5020((int)holder, resource);
                resource->Release();
            }
            else
            {
                FUN_00933510((GFxHolder *)holder,
                             "GASBitmapData::LoadBitmap: LoadMovieImageCallback failed "
                             "to load image \"%s\"\n",
                             text);
            }
        }
        else
        {
            // Only the path that checked the prefix reloads the name here.
            name = (Obj *volatile &)name;
        Lookup:
            Binding binding = {0, 0};
            Object key;
            key.FUN_0090F2A0(name->p->text);
            bool failed = !owner->FUN_0091AB00(&binding, &key);
            ReleaseStringData(key.p);
            if (failed)
            {
                if (binding.resource)
                    binding.resource->Release();
                owner->Release();
                return 0;
            }
            if ((binding.resource->GetResourceTypeCode() & 0xff00) != 0x100)
            {
                if (binding.resource)
                    binding.resource->Release();
                owner->Release();
                return 0;
            }
            {
                GFxResource *resource = binding.resource;
                if (resource)
                {
                    void *mem = FUN_00416D80(sizeof(GASBitmapData));
                    if (mem)
                        result = new (mem) GASBitmapData((int)holder);
                    else
                        result = 0;
                    result->FUN_009A5020((int)holder, resource);
                }
            }
            if (binding.resource)
                binding.resource->Release();
        }
        owner->Release();
    }
    return result;
}

#include "gfx/GMemory.h"
#include <windows.h>
struct RCNode
{
    int unk0, unk4;
    LONG refCount;
};
struct RCPtr
{
    RCNode *p;
    void Assign(const RCPtr &);
};
struct Payload
{
    int unk0;
    RCPtr ref;
    unsigned hash;
};
struct Value
{
    int next;
    int unk4;
    RCPtr ref;
    unsigned hash;
    int unk10;
};
struct TableData
{
    unsigned count, mask;
    Value entries[1];
};
struct Pair
{
    Payload *first;
    int *second;
};
Value *__fastcall FUN_009A9CE0(Value *, void *, const Value *);
struct Table
{
    TableData *data;
    void FUN_009AB640(unsigned);
    void FUN_009ABAC0(Pair *, unsigned);
};
// Inserts a pair into a chained hash table.
// From src/ThirdParty_Scaleform/0x009ABAC0_FUN_009ABAC0.cpp
// FUNCTION: 0x009ABAC0
void Table::FUN_009ABAC0(Pair *pair, volatile unsigned hash)
{
    Value temp;
    *(volatile int *)&temp.next = 0;
    if (!data)
        FUN_009AB640(8);
    else if (data->count * 5 > data->mask * 4 + 4)
        FUN_009AB640(data->mask * 2 + 2);
    TableData *current = data;
    unsigned index = hash;
    index &= current->mask;
    ++current->count;
    TableData *table = data;
    Value *entry = &table->entries[index];
    if (entry->next == -2)
    {
        Payload *p = pair->first;
        RCNode *ref = p->ref.p;
        temp.unk4 = p->unk0;
        InterlockedExchangeAdd(&ref->refCount, 1);
        temp.unk10 = *pair->second;
        temp.hash = p->hash;
        *(volatile int *)&entry->next = -1;
        *(volatile int *)&entry->unk4 = temp.unk4;
        *(RCNode *volatile *)&entry->ref.p = ref;
        InterlockedExchangeAdd(&ref->refCount, 1);
        entry->hash = temp.hash;
        entry->unk10 = temp.unk10;
        if (InterlockedExchangeAdd(&ref->refCount, -1) - 1 == 0)
            GMemory::Free(ref);
    }
    else
    {
        unsigned mask = table->mask;
        unsigned freeIndex = index;
        do
        {
            freeIndex = (freeIndex + 1) & mask;
        } while (table->entries[freeIndex].next != -2);
        unsigned home = entry->hash;
        home &= mask;
        Value *freeEntry = &table->entries[freeIndex];
        if (home == index)
        {
            if (freeEntry)
                FUN_009A9CE0(freeEntry, table, entry);
            Payload *p = pair->first;
            entry->unk4 = p->unk0;
            entry->ref.Assign(p->ref);
            entry->hash = p->hash;
            *(volatile int *)&entry->unk10 = *pair->second;
            *(volatile int *)&entry->next = freeIndex;
        }
        else
        {
            Value *prev = &table->entries[entry->hash & mask];
            while (prev->next != index)
                prev = &table->entries[prev->next];
            if (freeEntry)
                FUN_009A9CE0(freeEntry, table, entry);
            prev->next = freeIndex;
            Payload *p = pair->first;
            entry->unk4 = p->unk0;
            entry->ref.Assign(p->ref);
            entry->hash = p->hash;
            *(volatile int *)&entry->unk10 = *pair->second;
            entry->next = -1;
        }
    }
}

// Candidate for 0x009CEF90 FUN_009CEF90. Check: python tools/daocheck.py <this
// file> Lazily creates the 0x28-byte object stored at +0x0C of the owner;
// returns it (0 if the allocation failed).

#include "gfx/GMemory.h"

void *__fastcall FUN_009CED80(void *self);

struct Owner
{
    char pad0[0xc];
    void *object; // +0x0C
};

// From src/ThirdParty_Scaleform/0x009CEF90_FUN_009CEF90.cpp
// FUNCTION: 0x009CEF90
void *__fastcall FUN_009CEF90(Owner *self)
{
    if (self->object == 0)
    {
        void *mem = GMemory::Alloc(0x28);
        self->object = mem ? FUN_009CED80(mem) : 0;
    }
    return self->object;
}
