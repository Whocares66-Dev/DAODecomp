#include <string.h>
#include "GFxResource.h"       // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include <windows.h>
#include "GFxLoader.h" // verified class header (tools/adopt.py)

struct RefOps
{
    void(__thiscall *AddRef)(void *);
    void(__fastcall *Release)(void *, int);
};
struct ResourceVTable
{
    void *slots[5];
    float(__thiscall *Height)(GFxResource *);
    float(__thiscall *Width)(GFxResource *);
    void *slot7;
    float(__thiscall *Rate)(GFxResource *);
};
struct GFxSprite;
struct ObjectVTable
{
    void *slots[18];
    GFxResource *(__thiscall *GetResource)(GFxSprite *);
    void *slots2[60];
    void(__thiscall *SetIndex)(GFxSprite *, int);
};
struct GFxSprite
{
    ObjectVTable *vtable;
    int pad;
    RefOps *refs;
};
struct Entry
{
    int index;
    GFxSprite *object;
};
struct ArrayData
{
    Entry *data;
    unsigned size;
    unsigned capacity;
    void FUN_00951750(unsigned);
};
struct State
{
    char pad[0x1c];
    GFxSprite *object;
};
struct View
{
    int x, y, z, w, a, b;
    int pad[4];
    float sx, sy;
    int tail;
};
struct GFxMovieRoot
{
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void SetView(View *);
    char pad4[0x14];
    ArrayData entries;
    GFxSprite *current;
    GPtr<GFxResource> resource;
    char pad2c[8];
    bool flag;
    char pad35[0x8b];
    State *state;
    char padc4[0x30];
    float inverseRate;
    char padf8[0x8c8];
    bool dirty;
    char pad9c1[7];
    bool changed;
    bool FUN_00955340(int, GFxSprite *);
};
// Inserts a numbered object and updates the primary resource and view.

struct ScaleformData
{
    int unk0;
    unsigned flags;
};
struct ScaleformObject
{
    ScaleformData *data;
    int FUN_009520E0(void *key, unsigned mask);
    void *FUN_00955B90(void *key);
};

struct Ref
{
    int a, b;
    volatile LONG refs;
    char data[1];
};
struct Value
{
    unsigned char type;
    void FUN_00983360();
};
struct Node
{
    char pad[12];
    Ref *ref;
    char pad2[28];
    Value value;
};
int **__fastcall FUN_0090F280(int **);
int __fastcall FUN_0090EEA0(void *);
void __fastcall FUN_00913500(void **);
struct Args
{
    int type;
    Ref *source;
    Ref *copy;
};
void __fastcall FUN_0091DDC0(GFxLoader *, void *, void *, Args *);
bool __cdecl FUN_0094EFC0(int, Ref **, int *);
void __fastcall FUN_00955E30(void *, Ref **, Node *, GFxLoader *, Ref **, int);
// Processes a referenced resource and forwards the resulting value.

struct FUN_00927540_t
{
    FUN_00927540_t *next;
    char pad[0x38];
    int unk3C;
};
struct FUN_00956780_t
{
    struct Bucket
    {
        FUN_00927540_t *head;
        FUN_00927540_t *current;
        FUN_00927540_t *tail;
    } buckets[7];
    int unk54;
    void FUN_00956780(FUN_00927540_t *);
};
struct FUN_00956910_t
{
    int unk0;
    FUN_00956780_t *unk4;
    FUN_00927540_t *unk8;
    int unkC;
    int unk10;
    FUN_00927540_t *FUN_00956910();
};
// Removes the next matching entry from the buckets and releases the previous
// entry.

struct Obj
{
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    Obj(int value);
    int FUN_00956830();
};

struct GFxUnkOwner
{
    char pad0[4];
    void *unk4;
    void *unk8;
    void FUN_00956810();
};

// Repeatedly processes the temporary Obj, then releases its owner state.

// From src/ThirdParty_Scaleform/0x00955340_FUN_00955340.cpp
// FUNCTION: 0x00955340
bool GFxMovieRoot::FUN_00955340(int index, GFxSprite *object)
{
    unsigned i = 0;
    for (; i < entries.size; ++i)
    {
        if (entries.data[i].index >= index)
        {
            if (entries.data[i].index == index)
                return false;
            break;
        }
    }
    changed = true;
    if (object)
        object->refs->AddRef(object);
    ArrayData *arr = &entries;
    arr->FUN_00951750(arr->size + 1);
    if (i < arr->size - 1)
        memmove(arr->data + i + 1, arr->data + i, (arr->size - i - 1) * sizeof(Entry));
    Entry *e = arr->data + i;
    if (e)
    {
        e->index = index;
        if (object)
            object->refs->AddRef(object);
        e->object = object;
    }
    object->vtable->SetIndex(object, index);
    if (index == 0)
    {
        current = object;
        GFxResource *r = object->vtable->GetResource(object);
        resource = r;
        GFxResource *q = resource.GetPtr();
        GFxSprite *d = *reinterpret_cast<GFxSprite **>(reinterpret_cast<char *>(q) + 0x10);
        GFxSprite **target = &state->object;
        if (d)
            d->refs->AddRef(d);
        if (*target)
            (*target)->refs->Release(*target, 0);
        *target = d;
        inverseRate = 1.0f / (*reinterpret_cast<ResourceVTable **>(resource.GetPtr()))->Rate(resource.GetPtr());
        if (!flag)
        {
            r = object->vtable->GetResource(object);
            int h = (int)(*reinterpret_cast<ResourceVTable **>(r))->Width(r);
            int w = (int)(*reinterpret_cast<ResourceVTable **>(r))->Height(r);
            int h2 = (int)(*reinterpret_cast<ResourceVTable **>(r))->Width(r);
            int w2 = (int)(*reinterpret_cast<ResourceVTable **>(r))->Height(r);
            View v;
            v.x = w2;
            v.y = h2;
            v.z = 0;
            v.w = 0;
            v.a = w;
            v.b = h;
            v.sy = 1.0f;
            v.sx = 1.0f;
            v.tail = 0;
            v.pad[3] = 0;
            v.pad[2] = 0;
            v.pad[1] = 0;
            v.pad[0] = 0;
            SetView(&v);
        }
    }
    dirty = true;
    object->refs->Release(object, 0);
    return true;
}

// From src/ThirdParty_Scaleform/0x00955B90_FUN_00955B90.cpp
// FUNCTION: 0x00955B90
void *ScaleformObject::FUN_00955B90(void *key)
{
    ScaleformData *data = this->data;
    if (data != 0)
    {
        int index = FUN_009520E0(key, *(unsigned *)((*(int **)key) + 4) & data->flags);
        if (index >= 0)
        {
            void *entry = (char *)data + 0xc + index * 0x1c;
            if (entry != 0)
                return (char *)entry + 4;
        }
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00956640_FUN_00956640.cpp
// FUNCTION: 0x00956640
void __fastcall FUN_00956640(void *self, void *, Node *node, GFxLoader *loader, Ref **input)
{
    Ref *result;
    FUN_0090F280((int **)&result);
    Node *original = (Node *volatile &)node;
    int tag = 0;
    if (FUN_0090EEA0(&original->ref))
    {
        Args args;
        args.source = original->ref;
        args.type = 4;
        InterlockedExchangeAdd(&args.source->refs, 1);
        args.copy = *input;
        InterlockedExchangeAdd(&args.copy->refs, 1);
        FUN_0090F280((int **)&node);
        FUN_0091DDC0(loader, &node, &node, &args);
        char *filename = (char *)node + 12;
        int object = (int)loader->CreateMovie(filename, 0);
        if (object)
        {
            if (original->value.type == 6)
            {
                if (!FUN_0094EFC0(object, &result, &tag))
                    original->value.FUN_00983360();
            }
            else
                FUN_0094EFC0(object, &result, &tag);
            (*(void(__fastcall **)(int, int))(*(int *)(object + 8) + 4))(object, 0);
        }
        Ref *ptr = (Ref *)node;
        if (InterlockedExchangeAdd(&ptr->refs, -1) - 1 == 0)
            GMemory::Free(ptr);
        FUN_00913500((void **)&args);
    }
    FUN_00955E30(self, &result, original, loader, &result, tag);
    Ref *last = result;
    if (InterlockedExchangeAdd(&last->refs, -1) - 1 == 0)
        GMemory::Free(last);
}

// From src/ThirdParty_Scaleform/0x00956910_FUN_00956910.cpp
// FUNCTION: 0x00956910
FUN_00927540_t *FUN_00956910_t::FUN_00956910()
{
    FUN_00956780_t *list = unk4;
    if (list->unk54 != unk0)
    {
        unkC = 0;
        unk0 = list->unk54;
    }
    FUN_00927540_t *node = 0;
    while (unkC < 7)
    {
        int &index = unkC;
        node = list->buckets[index].head;
        FUN_00927540_t *prev = 0;
        while (node)
        {
            if (node->unk3C == unk10)
            {
                if (!prev)
                    list->buckets[index].head = node->next;
                else
                    prev->next = node->next;
                if (!node->next)
                    unk4->buckets[unkC].tail = prev;
                FUN_00927540_t **current = &unk4->buckets[unkC].current;
                if (node == *current)
                {
                    if (!node->next)
                        *current = prev;
                    else
                        *current = node->next;
                }
                node->next = 0;
                goto done;
            }
            prev = node;
            node = node->next;
        }
        unkC = index + 1;
    }
done:
    if (unk8)
        unk4->FUN_00956780(unk8);
    unk8 = node;
    return node;
}

// From src/ThirdParty_Scaleform/0x00957FD0_FUN_00957FD0.cpp
// FUNCTION: 0x00957FD0
void __fastcall FUN_00957FD0(void *value)
{
    Obj obj((int)value);
    while (obj.FUN_00956830() != 0)
    {
    }
    ((GFxUnkOwner *)&obj)->FUN_00956810();
}
