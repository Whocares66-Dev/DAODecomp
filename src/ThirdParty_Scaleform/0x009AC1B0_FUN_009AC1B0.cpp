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
