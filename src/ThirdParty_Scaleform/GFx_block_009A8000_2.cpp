#include <windows.h>
#include <stdlib.h>
#include "CSSHandler.h" // verified class header (tools/adopt.py)

namespace GMemory
{
void __stdcall Free(void *);
}
unsigned __stdcall FUN_0090F0D0(const unsigned char *, unsigned, unsigned);
// Initializes a result and hashes the referenced data while holding a
// reference.

struct Fields
{
    void FUN_00985A80(float value);
};

struct Token
{
    int type;
    const char *text;
    int unk8;
};
struct TokenList
{
    Token *items;
    unsigned count;
};
struct FieldList
{
    Fields **items;
    unsigned count;
};

// Parses a numeric token and applies it to every field in the list.

struct RefCounted
{
    int unk0;
    int unk4;
    volatile LONG refCount;
};

struct Handle
{
    int unk0;
    RefCounted *obj;
    int unk8;
    Handle(const Handle &o) : unk0(o.unk0), obj(o.obj)
    {
        InterlockedExchangeAdd(&obj->refCount, 1);
        unk8 = o.unk8;
    }
    void FUN_009A9C50(const Handle &other);
};

void FUN_009A9B10(Handle a, Handle b);

// Calls FUN_009A9B10 with by-value (ref-counted) copies of this and other.

namespace GMemory
{
void __stdcall Free(void *);
}
// Releases the reference-counted allocation and marks the object as invalid.

struct Obj
{
    void FUN_009A0E20(unsigned char);
};
struct List
{
    Obj **items;
    unsigned count;
};
struct Entry
{
    int type;
    char *text;
    unsigned length;
};
struct Entries
{
    Entry *items;
    unsigned count;
};
int FUN_00985740(const char *, const char *, int);
// Applies normal or bold styling to each object in the list.

struct RCNode
{
    int unk0, unk4;
    volatile LONG refCount;
};
struct RCPtr
{
    RCNode *p;
    void Assign(const RCPtr &);
};
struct Value
{
    unsigned unk0;
    int unk4;
    RCPtr unk8;
    unsigned unkC;
    int unk10;
    Value *FUN_009A9CE0(const Value *);
};
struct Data
{
    unsigned count, mask;
    Value entries[1];
};
struct Input
{
    int unk0;
    RCPtr unk4;
    unsigned unk8;
    int unkC;
};
struct Table
{
    Data *table;
    void FUN_009AB640(unsigned);
    void FUN_009AB8E0(const Input *, volatile unsigned);
};
// Inserts a value into a chained hash table.

struct GStrBuf
{
    int unk0;
    int unk4;
    LONG refCount;
};
struct GStrHolder
{
    GStrBuf *data;
    void Assign(const unsigned short *s, int len);
};

namespace GMemory
{
void __stdcall Free(void *ptr);
}
int **__fastcall FUN_0090F280(int **p);
int __cdecl FUN_0091F8A0(const unsigned short *s);

// Parses a style string with a TextStyleParserHandler; returns the parse
// result.
template <class T> struct GArrayDataBase
{
    int a, b, c;
    GArrayDataBase() : a(0), b(0), c(0)
    {
    }
    void Clear() throw();
};

template <> CSSHandler<wchar_t>::~CSSHandler();

struct TextStyleParserHandlerData
{
    void *owner;
    GArrayDataBase<GFxTextFormat *> arr;
};

struct TextStyleParserHandler : CSSHandler<wchar_t>, TextStyleParserHandlerData
{
    virtual void OnSelector(Token *, GArrayDataBase<GFxTextFormat *> *)
    {
    }
    virtual void OnEndRule(GArrayDataBase<GFxTextFormat *> *)
    {
    }
    virtual void OnDeclaration(Token *, GArrayDataBase<Token> *, GArrayDataBase<GFxTextFormat *> *)
    {
    }
};

template <> inline CSSHandler<wchar_t>::~CSSHandler()
{
    static_cast<TextStyleParserHandler *>(this)->arr.Clear();
}

struct BufHolder
{
    void *p;
    BufHolder() : p(0)
    {
    }
    void FUN_009A9BA0(int n) throw();
};

struct StyleParseState
{
    int a, b, c, d, e, f;
    BufHolder buf;
    int g, h;
    bool i, j;
    int pad[2];
    StyleParseState() : a(0xb), b(0), c(0), d(0xb), e(0), f(0), g(0), h(0), i(false), j(false)
    {
    }
    bool FUN_009AB2F0(int p1, int p2, CSSHandler<wchar_t> *h, GArrayDataBase<GFxTextFormat *> *arr) throw();
};

namespace GMemory
{
void __stdcall Free(void *ptr) throw();
}

struct Holder
{
    bool Run(int p1, int p2);
};

// From src/ThirdParty_Scaleform/0x009A90C0_FUN_009A90C0.cpp
// FUNCTION: 0x009A90C0
void *__fastcall FUN_009A90C0(void *self, void *, int value, unsigned *data)
{
    ((int *)self)[0] = value;
    ((unsigned *volatile *)self)[1] = data;
    InterlockedExchangeAdd((volatile LONG *)(data + 2), 1);
    unsigned size = data[0] & 0x7fffffff;
    ((unsigned *)self)[2] = FUN_0090F0D0((unsigned char *)(data + 3), size, 0x1505) + ((int *)self)[0];
    if (InterlockedExchangeAdd((volatile LONG *)(data + 2), -1) - 1 == 0)
        GMemory::Free(data);
    return self;
}

// From src/ThirdParty_Scaleform/0x009A9330_FUN_009A9330.cpp
// FUNCTION: 0x009A9330
void __stdcall FUN_009A9330(FieldList *fields, TokenList *tokens)
{
    Token *t = tokens->items;
    unsigned idx = 0;
    if (t[0].type == 2)
    {
        idx = 1;
        if (tokens->count < 2)
            return;
    }
    Token *tok = &t[idx];
    if (tok->type != 3)
        return;
    char *end = 0;
    const char *s = tok->text;
    float v = (float)strtod(s, &end);
    if (v != 0.0f)
    {
        for (unsigned i = 0; i < fields->count; i++)
            fields->items[i]->FUN_00985A80(v);
    }
}

// From src/ThirdParty_Scaleform/0x009A9C50_FUN_009A9C50.cpp
// FUNCTION: 0x009A9C50
void Handle::FUN_009A9C50(const Handle &other)
{
    FUN_009A9B10(*this, other);
}

// From src/ThirdParty_Scaleform/0x009A9CB0_FUN_009A9CB0.cpp
// FUNCTION: 0x009A9CB0
void __fastcall FUN_009A9CB0(int *p)
{
    int *allocation = (int *)p[2];
    if (InterlockedExchangeAdd((LONG *)&allocation[2], -1) - 1 == 0)
        GMemory::Free(allocation);
    *p = -2;
}

// From src/ThirdParty_Scaleform/0x009A9EF0_FUN_009A9EF0.cpp
// FUNCTION: 0x009A9EF0
void __stdcall FUN_009A9EF0(List *list, Entries *entries)
{
    unsigned index = 0;
    if (entries->items->type == 2)
    {
        index = 1;
        if (entries->count < 2)
            return;
    }
    Entry *entry = &entries->items[index];
    int type = entry->type;
    if (type != 0 && (type != 1 || entry->length <= 2))
        return;
    unsigned length = entry->length;
    char *text = entry->text;
    if (type == 1)
    {
        ++text;
        length -= 2;
    }
    unsigned n = length < 6 ? length : 6;
    if (FUN_00985740(text, "normal", n) == 0)
    {
        for (unsigned i = 0; i < list->count; ++i)
            list->items[i]->FUN_009A0E20(0);
    }
    else
    {
        if (length >= 4)
            length = 4;
        if (FUN_00985740(text, "bold", length) == 0)
            for (unsigned i = 0; i < list->count; ++i)
                list->items[i]->FUN_009A0E20(1);
    }
}

// From src/ThirdParty_Scaleform/0x009AB8E0_FUN_009AB8E0.cpp
// FUNCTION: 0x009AB8E0
void Table::FUN_009AB8E0(const Input *input, volatile unsigned hash)
{
    if (!table)
        FUN_009AB640(8);
    else if (table->count * 5 > (table->mask + 1) * 4)
        FUN_009AB640((table->mask + 1) * 2);
    Data *initial = table;
    unsigned index = hash;
    index &= initial->mask;
    ++initial->count;
    Data *data = table;
    Value *entry = &data->entries[index];
    if (entry->unk0 == 0xfffffffe)
    {
        entry->unk0 = 0xffffffff;
        entry->unk4 = input->unk0;
        entry->unk8.p = input->unk4.p;
        InterlockedExchangeAdd(&entry->unk8.p->refCount, 1);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        return;
    }
    unsigned next = index;
    do
    {
        next = (next + 1) & data->mask;
    } while (data->entries[next].unk0 != 0xfffffffe);
    unsigned home = entry->unkC & data->mask;
    Value *dest = &data->entries[next];
    if (home == index)
    {
        if (dest)
            dest->FUN_009A9CE0(entry);
        entry->unk4 = input->unk0;
        entry->unk8.Assign(input->unk4);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        (volatile unsigned &)entry->unk0 = next;
    }
    else
    {
        Value *prev = &data->entries[entry->unkC & data->mask];
        while (prev->unk0 != index)
            prev = &data->entries[prev->unk0];
        if (dest)
            dest->FUN_009A9CE0(entry);
        prev->unk0 = next;
        entry->unk4 = input->unk0;
        entry->unk8.Assign(input->unk4);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        (volatile unsigned &)entry->unk0 = 0xffffffff;
    }
}

namespace
{
struct GFxTextStyleManager
{
    int FUN_009ABC60(int a, GStrHolder *h);
    int GetStyle(int a, const unsigned short *s, int len);
};

// Builds a temporary refcounted string from (s, len) (len -1 = measure) and
// forwards it to FUN_009ABC60.
// From src/ThirdParty_Scaleform/0x009ABD60_FUN_009ABD60.cpp
// FUNCTION: 0x009ABD60
int GFxTextStyleManager::GetStyle(int a, const unsigned short *s, int len)
{
    if (len == -1)
        len = FUN_0091F8A0(s);
    GStrHolder h;
    FUN_0090F280((int **)&h);
    h.Assign(s, len);
    int r = FUN_009ABC60(a, &h);
    GStrBuf *d = h.data;
    if (InterlockedExchangeAdd(&d->refCount, -1) - 1 == 0)
        GMemory::Free(d);
    return r;
}
} // namespace

// From src/ThirdParty_Scaleform/0x009ABFA0_FUN_009ABFA0.cpp
// FUNCTION: 0x009ABFA0
bool Holder::Run(int p1, int p2)
{
    StyleParseState st;
    bool r;
    {
        TextStyleParserHandler h;
        h.owner = this;
        r = st.FUN_009AB2F0(p1, p2, &h, &h.arr);
    }
    st.buf.FUN_009A9BA0(0);
    if (st.buf.p)
        GMemory::Free(st.buf.p);
    return r;
}
