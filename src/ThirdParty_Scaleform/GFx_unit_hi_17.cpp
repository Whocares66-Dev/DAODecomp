#include <windows.h>
#include <new>

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory

struct Data
{
    int unk0, unk4;
    volatile LONG refs;
};

struct Str
{
    Data *p;
    Str()
    {
        FUN_0090F280((int **)this);
    }
    Str(const Str &x) : p(x.p)
    {
        InterlockedExchangeAdd(&p->refs, 1);
    }
    static int **__fastcall FUN_0090F280(int **);
    void FUN_0090F560(const wchar_t *, unsigned);
};

__forceinline void release(Data *p)
{
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
}

struct Input
{
    int unk0;
    wchar_t *text;
    unsigned len;
};
struct Handle
{
    int kind;
    Str data;
    unsigned hash;
    Handle(int, Str) throw();
};
struct GFxTextFormat
{
    GFxTextFormat() throw();
};
typedef GFxTextFormat Value;
void __fastcall FUN_009AB7B0(Value *);

struct Entry
{
    int unk0, unk4, unk8;
    Value *value;
    int unk10;
};
struct Storage
{
    int unk0;
    unsigned mask;
    int unk8;
    Entry entries[1];
};
struct Pair
{
    Handle *key;
    Input **value;
};
struct Table
{
    Storage *storage;
    int FUN_009AA900(const Handle &, unsigned);
    void FUN_009ABAC0(Pair *, volatile unsigned);
};

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    void Resize(unsigned);
};
template <class Char> struct TextStyleParserHandler
{
    int unk0;
    Table *table;
    void FUN_009AC1B0(Input *, GArrayDataBase<Value *> *);
};

// Parses a style key, finds or creates its format, and appends it.
template <>
// From src/ThirdParty_Scaleform/0x009AC1B0_FUN_009AC1B0.cpp
// FUNCTION: 0x009AC1B0
void TextStyleParserHandler<wchar_t>::FUN_009AC1B0(Input *input, GArrayDataBase<Value *> *out)
{
    Str s;
    int kind = 0;
    if (input->len > 0 && *input->text == L'.')
    {
        kind = 1;
        s.FUN_0090F560(input->text + 1, input->len - 1);
    }
    else
    {
        s.FUN_0090F560(input->text, input->len);
    }
    Handle key(kind, s);
    Table *t = table;
    Value *value = 0;
    if (t->storage)
    {
        unsigned hash = key.hash;
        hash &= t->storage->mask;
        int i = t->FUN_009AA900(key, hash);
        if (i >= 0)
        {
            Entry *e = &t->storage->entries[i];
            if (e && &e->value)
                value = e->value;
        }
    }
    if (value == 0)
    {
        void *p = GMemory::Alloc(0x58);
        value = p ? (Value *)new (p) GFxTextFormat : 0;
        input = (Input *)value;
        Pair pair = {&key, &input};
        table->FUN_009ABAC0(&pair, key.hash);
    }
    else
    {
        FUN_009AB7B0(value);
    }
    unsigned n = out->size + 1;
    out->Resize(n);
    out->data[n - 1] = value;
    release(key.data.p);
    release(s.p);
}

struct Object;
struct GASValue
{
    void FUN_00984200(Object *);
    double FUN_00983A20(void *);
};
struct State;

struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct ObjectVTable
{
    void(__thiscall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    ObjectVTable *unk8;
    char padC[0x24];
    float values[8];
};
struct State
{
    char *FUN_00983430(unsigned);
    int unk0;
    GASValue *unk4;
    Interface *unk8;
    int unkC, unk10, unk14;
    void *unk18;
    int unk1C;
};
// Applies eight numeric arguments to an object's values.
// From src/ThirdParty_Scaleform/0x009C88C0_FUN_009C88C0.cpp
// FUNCTION: 0x009C88C0
void FUN_009C88C0(State *s)
{
    if (s->unk8 && s->unk8->f2() == 0x12)
    {
        Object *o = s->unk8 ? (Object *)((char *)s->unk8 - 0x10) : 0;
        if (o)
            o->unk8->addref(o);
        s->unk4->FUN_00984200(o);
        if (s->unk1C > 7)
        {
            o->values[0] = ((GASValue *)s->FUN_00983430(0))->FUN_00983A20(s->unk18);
            o->values[2] = ((GASValue *)s->FUN_00983430(1))->FUN_00983A20(s->unk18);
            o->values[4] = ((GASValue *)s->FUN_00983430(2))->FUN_00983A20(s->unk18);
            o->values[6] = ((GASValue *)s->FUN_00983430(3))->FUN_00983A20(s->unk18);
            o->values[1] = ((GASValue *)s->FUN_00983430(4))->FUN_00983A20(s->unk18);
            o->values[3] = ((GASValue *)s->FUN_00983430(5))->FUN_00983A20(s->unk18);
            o->values[5] = ((GASValue *)s->FUN_00983430(6))->FUN_00983A20(s->unk18);
            o->values[7] = ((GASValue *)s->FUN_00983430(7))->FUN_00983A20(s->unk18);
        }
        if (o)
            o->unk8->release(o, 0);
    }
}
