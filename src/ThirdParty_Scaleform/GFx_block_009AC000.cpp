#include "gfx/GMemory.h"
#include <windows.h>
#include <new>

void FUN_009AF0B0();

struct Ref
{
    unsigned *p;
    Ref(const Ref &r) : p(r.p)
    {
        InterlockedExchangeAdd((LONG *)(p + 2), 1);
    }
};
struct Str
{
    unsigned *p;
    void FUN_0090F280();
    void FUN_0090F610(const char *, unsigned);
};
struct Handle
{
    int type;
    Ref data;
    unsigned hash;
    Handle(int, Ref);
};
struct GFxTextFormat
{
    char pad[0x58];
    GFxTextFormat() throw();
};
void __fastcall FUN_009AB7B0(GFxTextFormat *);
struct Entry
{
    Handle key;
    GFxTextFormat *value;
    int next;
};
struct TableData
{
    unsigned count, mask;
    int unk8;
    Entry entries[1];
};
struct Pair
{
    Handle *first;
    GFxTextFormat **second;
};
struct Table
{
    TableData *data;
    int FUN_009AA900(const Handle &, unsigned);
    void FUN_009ABAC0(Pair *, unsigned);
};
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    void Resize(unsigned);
};
struct Input
{
    int unk0;
    const char *text;
    unsigned length;
};
template <class T> struct TextStyleParserHandler
{
    void *vftable;
    Table *table;
    void FUN_009AC070(Input *, GArrayDataBase<GFxTextFormat *> *);
};
// Finds or creates a formatting object for a selector and appends it to the
// array.

struct State;
struct GASValue
{
    unsigned char type;
    unsigned char b1, b2, b3;
    int pad1, pad2, pad3;
    GASValue *FUN_00983020(GASValue *, unsigned int);
    void FUN_00980E50(GASValue *);
    void FUN_00983360();
};
void __fastcall FUN_00980BF0(State *);
struct GASObject
{
    void SetMemberRaw(void *, void *, GASValue *, void *);
};
// Copies a value and invokes the embedded object's operation.

__forceinline unsigned Scan(int *p)
{
    unsigned limit = p[1], n = 0;
    int *q = p + 2;
    do
    {
        if (*q != -2)
            break;
        ++n;
        q += 5;
    } while (n <= limit);
    return n;
}
struct FUN_009ADD30
{
    int *items;
    int *Function(int *out);
};
// Finds the first occupied 20-byte entry and returns its owner and index.

class LookupData
{
  public:
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual bool f30(void *, const char *);
    int FUN_0094E080(int);
};
struct Value
{
    int type;
    int unk4;
    double number;
};
typedef struct
{
    int pad[5];
    LookupData **unk14;
} Object;
// Checks the candidate list state and looks up its associated entry.

struct Blob44
{
    int d[11];
};

struct UnknownObject
{
    void FUN_0094D8A0(const Blob44 &source);
};

struct Holder
{
    virtual void v0();
    UnknownObject **unk14;
};

struct Widget
{
    int pad04[4];
    UnknownObject **unk14;
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void Apply(const Blob44 &b);
    bool FUN_009AE730();
    bool FUN_009AE7E0(const Blob44 &b);
};

// Updates the wrapped object with b, then applies it if the check passes.

struct Obj
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60(unsigned *);
    int pad[4];
    Obj **unk14;
    bool FUN_009AE730();
    void Copy(unsigned *);
    bool FUN_009AE820(unsigned *);
};
// Copies through the virtual operation or the referenced object when available.

// best attempt, score 12 (0 = match), Claude Sonnet (subscription): best score
// 12 (best.cpp): everything matches except the load of the callee's out-param:
// original does 'mov esi,[esp+8]; test esi,esi; mov edx,[esi]; mov ecx,esi'
// while mine does 'mov ecx,[esp+8]; test ecx,ecx; mov esi,ecx; mov edx,[ecx]'
// (3 spots, 12 bytes). Shape that gets there: callee 0x009AE9F0 as
// Context::GetItem(Item** out) __thiscall void, local tmp, Item* n=tmp, bool r
// with if(n&&GetType()==4&&Check()&&n==other) r=true; else r=false; then
// release if(n). Tried: direct &n (reloads, 102), smart-ptr struct with dtor
// (adds EH, 188), forceinline helper (57), returning Item** and *ret (82; esi
// loaded from [eax]), early-return forms (73-108).
struct Item;
struct ItemOps
{
    void(__thiscall *first)(Item *);
    void(__fastcall *second)(Item *, int);
};
struct Item
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual int GetType();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual bool Check();
    int unk4;
    ItemOps *unk8;
};
struct Context
{
    void FUN_009AE9F0(Item **);
};
struct Owner
{
    char pad0[0x14];
    Context **unk14;
    bool FUN_009AEA70(Item *other);
};

// Tests whether the retrieved item matches the argument, then releases it.

struct Comparator
{
    int FUN_009AF220(int *item, float key);
};
struct SearchArray
{
    int **items;
    int count;
};
// Binary searches a sorted pointer array by the supplied float key.

struct UnknownAt0
{
    int unk0;
    int unk4;
};
int FUN_009AF3F0(UnknownAt0 *, int, int);

// From src/ThirdParty_Scaleform/0x009AC070_FUN_009AC070.cpp
// FUNCTION: 0x009AC070
template <> void TextStyleParserHandler<char>::FUN_009AC070(Input *input, GArrayDataBase<GFxTextFormat *> *out)
{
    Str str;
    str.FUN_0090F280();
    int type = 0;
    if (input->length > 0 && input->text[0] == '.')
    {
        type = 1;
        str.FUN_0090F610(input->text + 1, input->length - 1);
    }
    else
        str.FUN_0090F610(input->text, input->length);
    Handle key(type, *(Ref *)&str);
    GFxTextFormat *value = 0;
    Table *t = table;
    if (t->data)
    {
        unsigned hash = t->data->mask & key.hash;
        int i = t->FUN_009AA900(key, hash);
        if (i >= 0)
        {
            Entry *e = &t->data->entries[i];
            if (e && &e->value)
                value = e->value;
        }
    }
    if (!value)
    {
        void *mem = GMemory::Alloc(0x58);
        value = mem ? new (mem) GFxTextFormat : 0;
        Pair pair = {&key, (GFxTextFormat **)&input};
        input = (Input *)value;
        table->FUN_009ABAC0(&pair, key.hash);
    }
    else
        FUN_009AB7B0(value);
    unsigned n = out->size + 1;
    out->Resize(n);
    out->data[n - 1] = value;
    unsigned *q = key.data.p;
    if (InterlockedExchangeAdd((LONG *)(q + 2), -1) - 1 == 0)
        GMemory::Free(q);
    q = str.p;
    if (InterlockedExchangeAdd((LONG *)(q + 2), -1) - 1 == 0)
        GMemory::Free(q);
}

// From src/ThirdParty_Scaleform/0x009AC2F0_FUN_009AC2F0.cpp
// FUNCTION: 0x009AC2F0
int __fastcall FUN_009AC2F0(void *p, void *)
{
    return ((*(unsigned char *)((char *)p + 0x2A) & 1) != 0) && (*(int *)((char *)p + 0x20) == 0);
}

// From src/ThirdParty_Scaleform/0x009AC540_FUN_009AC540.cpp
// FUNCTION: 0x009AC540
bool __fastcall FUN_009AC540(char *self, void *, int *context, GASValue *value)
{
    GASValue local;
    ((GASValue *)(self + 0x34))->FUN_00980E50(value->FUN_00983020(&local, 0));
    FUN_00980BF0((State *)&local);
    *(unsigned char *)&value = 3;
    local.type = 10;
    ((GASObject *)(self + 0x10))->SetMemberRaw(context, (char *)*context + 0x124, &local, &value);
    if (local.type >= 5)
        local.FUN_00983360();
    return true;
}

// From src/ThirdParty_Scaleform/0x009ADD30_FUN_009ADD30.cpp
// FUNCTION: 0x009ADD30
int *FUN_009ADD30::Function(int *out)
{
    int *p = items;
    FUN_009ADD30 *owner;
    unsigned n;
    if (!p)
    {
        owner = 0;
        n = 0;
    }
    else
    {
        n = Scan(p);
        owner = this;
    }
    out[1] = n;
    out[0] = (int)owner;
    return out;
}

// From src/ThirdParty_Scaleform/0x009AE730_FUN_009AE730.cpp
// FUNCTION: 0x009AE730
bool __fastcall FUN_009AE730(Object *self)
{
    if (*self->unk14)
    {
        Value value;
        value.type = 0;
        if (!(*self->unk14)->f30(&value, "_global.gfx_ime_candidate_list_state"))
        {
            value.type = 3;
            value.number = 0.0;
        }
        return (*self->unk14)->FUN_0094E080(9999) && value.number == 2.0;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009AE7E0_FUN_009AE7E0.cpp
// FUNCTION: 0x009AE7E0
bool Widget::FUN_009AE7E0(const Blob44 &b)
{
    if (*unk14 != 0)
        (*unk14)->FUN_0094D8A0(b);
    if (FUN_009AE730())
    {
        Apply(b);
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009AE820_FUN_009AE820.cpp
// FUNCTION: 0x009AE820
bool Obj::FUN_009AE820(unsigned *out)
{
    if (FUN_009AE730())
    {
        v60(out);
        return true;
    }
    if (*unk14)
    {
        (*unk14)->Copy(out);
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009AEA70_FUN_009AEA70.cpp
// FUNCTION: 0x009AEA70
bool Owner::FUN_009AEA70(Item *other)
{
    if (*unk14 != 0)
    {
        Item *tmp;
        (*unk14)->FUN_009AE9F0(&tmp);
        Item *n = *(Item *volatile *)&tmp;
        bool r;
        if (n && n->GetType() == 4 && n->Check() && n == other)
            r = true;
        else
            r = false;
        if (n)
            n->unk8->second(n, 0);
        return r;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009AF200_FUN_009AF200.cpp
// FUNCTION: 0x009AF200
void __stdcall FUN_009AF200(int unused)
{
    FUN_009AF0B0();
}

// From src/ThirdParty_Scaleform/0x009AF480_FUN_009AF480.cpp
// FUNCTION: 0x009AF480
int FUN_009AF480(SearchArray *array, float *key, Comparator *comparator)
{
    int low = 0;
    int count = array->count;
    if (count > 0)
    {
        int **items = array->items;
        do
        {
            int half = count >> 1;
            int result = comparator->FUN_009AF220(items[half + low], *key);
            if (result < 0)
            {
                low = half + low + 1;
                count += -1 - half;
            }
            else
            {
                count = half;
            }
        } while (count > 0);
    }
    return low;
}

// From src/ThirdParty_Scaleform/0x009AF820_FUN_009AF820.cpp
// FUNCTION: 0x009AF820
int FUN_009AF820(UnknownAt0 *param1, int param2, int param3)
{
    int result = FUN_009AF3F0(param1, param2, param3);
    if (result == param1->unk4)
        return result + -1;
    return result;
}
