#include <intrin.h>

class GMemory
{
  public:
    static void __stdcall Free(void *ptr);
};

struct ItemObject;

struct ItemMethods
{
    void *unk0;
    void(__fastcall *Release)(ItemObject *, void *);
};

struct ItemObject
{
    int unk0, unk4;
    ItemMethods *unk8;
};

struct Element
{
    unsigned unk0;
    ItemObject *unk4;
};

struct ArrayData
{
    Element *data;
    unsigned count;
    unsigned capacity;

    void FUN_00933B10(volatile unsigned requested);
    void FUN_00951750(unsigned newSize);
};

__forceinline void Release(ItemObject *&object)
{
    if (object)
    {
        object->unk8->Release(object, 0);
    }
}

__forceinline void ClearCapacity(ArrayData *self, unsigned packed)
{
    unsigned flags = packed >> 30;
    if (flags)
    {
        if ((unsigned char)(flags >> 1) & 1)
        {
            if ((packed & 0x3fffffff) > 0)
                return;
        }
        if (flags & 1)
            return;
    }

    self->capacity = packed & 0xc0000000;
    if (self->data)
        GMemory::Free(self->data);
    self->data = 0;
}

// Resizes the array, releasing removed references and clearing newly added
// references.

struct Ref
{
    int pad[3];
    int count;
};
struct Object;
struct Interface
{
    void(__thiscall *AddRef)(Object *);
};
struct Object
{
    int pad[2];
    Interface *iface;
};
struct Tail
{
    void FUN_00980E00(void *, int);
};
struct Data
{
    Object *object;
    int *count;
    int tail;
};
struct Input
{
    Ref **ref;
    Data *data;
};
struct Output
{
    Ref *ref;
    Object *object;
    int *count;
    Tail tail;
};
// Copies references and initializes the trailing data from the input.

typedef unsigned char byte;
typedef bool(__thiscall *Check)(void *);
typedef void(__thiscall *Notify)(void *, void *);
typedef void(__thiscall *RefAdd)(void *);
typedef void(__fastcall *RefRelease)(void *, int);
struct Value
{
    int x;
    __forceinline Value(const Value &v) : x(v.x)
    {
    }
};
typedef void(__thiscall *Begin)(void *, Value, void *, float, float, float, float);
typedef void(__thiscall *End)(void *);
struct RefObject
{
    int a, b;
    void **v;
};
struct RefFields
{
    void *unk00;
    int unk04, unk08, unk0c, unk10;
    RefObject *unk14;
};
struct ScaleformThing
{
    RefFields fields;
    int pad[(0x148 - 0x18) / 4];
    ScaleformThing *FUN_009D6A60(int, int, int, float, int);
};
void __fastcall FUN_009D6830(RefFields *);
void __fastcall FUN_0094EB40(void *, void *, int);
struct GFxMovieRoot
{
    char pad0[0x18];
    struct Entry
    {
        int a;
        void *object;
    } *entries;
    unsigned count;
    int unk20;
    int unk24;
    void *unk28;
    char pad2c[0x38 - 0x2c];
    char unk38[0x34];
    float unk6c;
    char pad70[0x18];
    float unk88, unk8c, unk90, unk94;
    char pad98[0x10];
    int unka8;
    char padac[0x14];
    char *unkc0;
    byte unkc4;
    char padc5[3];
    RefObject *unkc8;
    char padcc[0x8f4 - 0xcc];
    Value unk8f4;
    void FUN_0094EB40(ScaleformThing *);
    void FUN_00950DB0(ScaleformThing *);
    void FUN_009525C0();
};
// Renders the active entries using a temporary Scaleform context.

// From src/ThirdParty_Scaleform/0x00952090_FUN_00952090.cpp
// FUNCTION: 0x00952090
Output *__fastcall FUN_00952090(Output *self, void *, Input *in)
{
    self->ref = *in->ref;
    ++self->ref->count;
    Data *data = in->data;
    if (data->object)
        data->object->iface->AddRef(data->object);
    self->object = data->object;
    int *count = data->count;
    if (count)
        ++*count;
    self->count = data->count;
    self->tail.FUN_00980E00(&data->tail, 0);
    return self;
}

// From src/ThirdParty_Scaleform/0x009525C0_FUN_009525C0.cpp
// FUNCTION: 0x009525C0
void GFxMovieRoot::FUN_009525C0()
{
    if (unk24)
    {
        unsigned i = 0;
        for (; i < count; ++i)
        {
            if ((*(Check **)entries[i].object)[3](entries[i].object))
            {
                int a;
                if (unkc0)
                    a = (int)(unkc0 + 0x10);
                else
                    a = 0;
                int *p = (int *)unk28;
                volatile float f = unk6c;
                int c = p[7];
                int b = *(int *)(((volatile int *)p)[5] + 0x20);
                ScaleformThing context;
                context.FUN_009D6A60(a, b, c + 0x1c, f, (int)&unka8);
                if (context.fields.unk00 && *(void **)((char *)context.fields.unk00 + 0x14))
                {
                    unkc4 = 1;
                    if (context.fields.unk14)
                        ((RefAdd)context.fields.unk14->v[0])(context.fields.unk14);
                    if (unkc8)
                        ((RefRelease)unkc8->v[1])(unkc8, 0);
                    *(RefObject *volatile *)&unkc8 = context.fields.unk14;
                    void *q = *(void **)((char *)context.fields.unk00 + 0x14);
                    (*(Begin **)q)[5](q, unk8f4, unk38, unk88, unk90, unk8c, *(volatile float *)&unk94);
                    for (i = 0; i < count; ++i)
                        (*(Notify **)entries[i].object)[24](entries[i].object, &context);
                    FUN_0094EB40(&context);
                    FUN_00950DB0(&context);
                    q = *(void **)((char *)context.fields.unk00 + 0x14);
                    (*(End **)q)[6](q);
                    unkc4 = 0;
                }
                FUN_009D6830(&context.fields);
                return;
            }
        }
    }
}
