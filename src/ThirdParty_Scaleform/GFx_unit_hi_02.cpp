struct Arg;
struct Wrapper
{
    int FUN_0099DF80(Arg *);
};
struct Entry
{
    int next;
    int hash;
    Wrapper value;
};
struct Table
{
    int pad[2];
    Entry entries[1];
};
// Finds a matching entry in a chain indexed by the supplied hash.
// From src/ThirdParty_Scaleform/0x0099EAD0_FUN_0099EAD0.cpp
// FUNCTION: 0x0099EAD0
int __fastcall FUN_0099EAD0(Table **table, void *, Arg *arg, int hash)
{
    Entry *entry = &(*table)->entries[hash];
    int index = hash;
    if (entry->next != -2 && entry->hash == hash)
    {
        do
        {
            if (entry->hash == hash && (char)entry->value.FUN_0099DF80(arg))
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &(*table)->entries[index];
        } while (true);
    }
    return -1;
}

struct GFxTextFormat;
struct RefObj
{
    int pad[3];
    int refs;
    void FUN_009802B0() throw();
};
struct GStringData
{
    unsigned length;
    int pad[2];
    char text[1];
};
struct GString
{
    GStringData *p;
    __forceinline unsigned GetLength() const
    {
        return p->length & 0x7fffffff;
    }
    __forceinline const char *GetText() const
    {
        return p->text;
    }
    int FUN_0090EEA0() throw();
};
struct GFxTextFormat
{
    char pad[0x10];
    GString font, url;
    int unk18, unk1c;
    unsigned color;
    short spacing;
    unsigned short size;
    unsigned char flags, unk29;
    unsigned short presence;
    bool Hpcolor() const
    {
        return ((unsigned char)(presence >> 0) & 1) != 0;
    }
    bool Hpspacing() const
    {
        return ((unsigned char)(presence >> 1) & 1) != 0;
    }
    bool Hpfont() const
    {
        return ((unsigned char)(presence >> 2) & 1) != 0;
    }
    bool Hpsize() const
    {
        return ((unsigned char)(presence >> 3) & 1) != 0;
    }
    bool Hpbold() const
    {
        return ((unsigned char)(presence >> 4) & 1) != 0;
    }
    bool Hpitalic() const
    {
        return ((unsigned char)(presence >> 5) & 1) != 0;
    }
    bool Hpunderline() const
    {
        return ((unsigned char)(presence >> 6) & 1) != 0;
    }
    bool Hpkerning() const
    {
        return ((unsigned char)(presence >> 7) & 1) != 0;
    }
    unsigned Hpurl() const
    {
        return presence & 0x100;
    }
    GFxTextFormat &FUN_00925AC0(const GFxTextFormat &) throw();
    const GString &FUN_009A0850() const throw();
};
#pragma pack(push, 4)
float FUN_00915B20(float) throw();
struct Arg;
struct Environment;
struct StringHandle
{
    RefObj *p;
    StringHandle()
    {
    }
    __forceinline StringHandle &Create(Environment &, const GString &);
    StringHandle(RefObj *q) : p(q)
    {
        ++p->refs;
    }
    ~StringHandle()
    {
        if (!--p->refs)
            p->FUN_009802B0();
    }
};
struct Value
{
    union {
        unsigned char type;
        int header;
    };
    union {
        bool boolean;
        double number;
        RefObj *object;
    } data;
    int tail;
    void FUN_00983360() throw();
    Value()
    {
    }
    enum NullTag
    {
        Null
    };
    Value(NullTag) : type(1)
    {
    }
    Value(bool b) : type(2)
    {
        data.boolean = b;
    }
    Value &SetBool(bool b)
    {
        type = 2;
        data.boolean = b;
        return *this;
    }
    Value(double n) : type(3)
    {
        data.number = n;
    }
    Value &SetTwips(int n)
    {
        type = 3;
        data.number = FUN_00915B20((float)n);
        return *this;
    }
    Value &SetNumber(double n)
    {
        type = 3;
        data.number = n;
        return *this;
    }
    Value &SetString(const StringHandle &s)
    {
        type = 5;
        data.object = s.p;
        ++s.p->refs;
        return *this;
    }
    Value(const StringHandle &s) : type(5)
    {
        data.object = s.p;
        ++s.p->refs;
    }
    Value(float n) : type(3)
    {
        data.number = FUN_00915B20(n);
    }
    ~Value()
    {
        if (type >= 5)
            FUN_00983360();
    }
};
struct Pool
{
    RefObj *FUN_009803E0(const char *, unsigned) throw();
};
struct Environment
{
    char pad[0x22c];
    Pool pool;
    __forceinline StringHandle CreateString(const GString &s)
    {
        return StringHandle(pool.FUN_009803E0(s.p->text, s.p->length & 0x7fffffff));
    }
};
struct Context
{
    char pad[0x10];
    Environment env;
    char pad2[0x57];
    char mode;
};
struct Arg
{
    Context *context;
};
__forceinline StringHandle &StringHandle::Create(Environment &env, const GString &s)
{
    unsigned length = s.GetLength();
    const char *text = s.GetText();
    p = env.pool.FUN_009803E0(text, length);
    ++p->refs;
    return *this;
}
struct Object
{
    bool FUN_00920270(Arg *, const char *, const Value &) throw();
};
float FUN_00915B20(float) throw();
struct ScaleformTextFormatObject
{
    char pad[0x10];
    Object object;
    char pad2[0x1f];
    GFxTextFormat format;
    void FUN_009A2710(Arg *, GFxTextFormat *);
};
// Copies text formatting fields into script properties.
// From src/ThirdParty_Scaleform/0x009A2710_FUN_009A2710.cpp
// FUNCTION: 0x009A2710
void ScaleformTextFormatObject::FUN_009A2710(Arg *arg, GFxTextFormat *fmt)
{
    format.FUN_00925AC0(*fmt);
    Value undefined(Value::Null);
    const Value *missing = &undefined;
    object.FUN_00920270(arg, "bold", fmt->Hpbold() ? (const Value &)Value().SetBool((fmt->flags & 1) != 0) : *missing);
    object.FUN_00920270(arg, "italic",
                        fmt->Hpitalic() ? (const Value &)Value().SetBool(((fmt->flags >> 1) & 1) != 0) : *missing);
    object.FUN_00920270(arg, "underline",
                        fmt->Hpunderline() ? (const Value &)Value().SetBool(((fmt->flags >> 2) & 1) != 0) : *missing);
    object.FUN_00920270(arg, "size", fmt->Hpsize() ? (const Value &)Value().SetTwips(fmt->size) : *missing);
    object.FUN_00920270(
        arg, "font",
        fmt->Hpfont() ? (const Value &)Value().SetString(StringHandle().Create(arg->context->env, fmt->FUN_009A0850()))
                      : *missing);
    object.FUN_00920270(arg, "color",
                        fmt->Hpcolor() ? (const Value &)Value().SetNumber((double)(fmt->color & 0xffffff)) : *missing);
    object.FUN_00920270(arg, "letterSpacing",
                        fmt->Hpspacing() ? (const Value &)Value().SetTwips(fmt->spacing) : *missing);
    object.FUN_00920270(arg, "kerning",
                        fmt->Hpkerning() ? (const Value &)Value().SetBool(((fmt->flags >> 3) & 1) != 0) : *missing);
    object.FUN_00920270(arg, "url",
                        fmt->Hpurl() && fmt->url.FUN_0090EEA0()
                            ? (const Value &)Value().SetString(StringHandle().Create(arg->context->env, fmt->url))
                            : *missing);
    if (arg->context->mode == 1)
        object.FUN_00920270(
            arg, "alpha",
            fmt->Hpcolor() ? (const Value &)Value().SetNumber((double)(fmt->color >> 24) * 100.0 / 255.0) : *missing);
}

#include "gfx/GMemory.h"
#include <new>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int pad[3];
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    GASObject(int) throw();
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
};
class GASBitmapData : public GASObject
{
  public:
    int pad[7];
    int unk30;
    GASBitmapData(int) throw();
    virtual ~GASBitmapData() throw();
    void FUN_009A4F00(int) throw();
};
struct Slot
{
    void *fn0;
    void(__fastcall *fn1)(void *, int);
};
struct Raw
{
    int a;
    int w4;
    Slot *w8;
};
struct Registry
{
    void FUN_00984200(Raw *obj);
};
struct Owner
{
    int unk0;
    Registry *unk4;
    int pad[4];
    int unk18;
};

// Creates a bitmap data object, registers it, then calls its slot 1 through
// field +8.
// From src/ThirdParty_Scaleform/0x009A5380_FUN_009A5380.cpp
// FUNCTION: 0x009A5380
void FUN_009A5380(Owner *o)
{
    Raw *m = (Raw *)GMemory::Alloc(0x34);
    Raw *r;
    if (m)
    {
        m->w4 = 0x56471e89;
        m->w8 = (Slot *)0x9fe1234a;
        r = (Raw *)new (m) GASBitmapData(o->unk18);
    }
    else
    {
        r = 0;
    }
    o->unk4->FUN_00984200(r);
    if (r)
        r->w8->fn1(r, 0);
}

#include "gfx/GMemory.h"
struct Tag
{
    unsigned low : 1;
    unsigned high : 1;
};
template <class T> class TextStyleParserHandler
{
  public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3(int *value);
};
// From src/ThirdParty_Scaleform/0x009AB890_FUN_009AB890.cpp
// FUNCTION: 0x009AB890 TextStyleParserHandler<char>::vfunction3
template <> void TextStyleParserHandler<char>::vfunction3(int *value)
{
    unsigned bits = (unsigned)value[2];
    unsigned tag = bits >> 30;
    value[1] = 0;
    if (tag)
    {
        if (((unsigned char)(tag >> 1) & 1))
        {
            if ((bits & 0x3fffffff) > 0)
                return;
        }
        if (tag & 1)
            return;
    }
    value[2] = bits & 0xc0000000;
    if (value[0])
        GMemory::Free((void *)value[0]);
    value[0] = 0;
}

struct ScaleformObject
{
    char pad0[0x679];
    unsigned char unk679;
    unsigned char unk67A;
    unsigned char unk67B;
    void SetByte(int offset, unsigned char value);
};

// Writes a byte to one of three fields selected by offset.
// From src/ThirdParty_Scaleform/0x009B3CD0_FUN_009B3CD0.cpp
// FUNCTION: 0x009B3CD0
void ScaleformObject::SetByte(int offset, unsigned char value)
{
    switch (offset)
    {
    case 0x91:
        unk67B = value;
        return;
    case 0x90:
        unk679 = value;
        return;
    case 0x14:
        unk67A = value;
        return;
    }
}

struct GASValue;
struct Object;
struct State
{
    Object *unk0;
    Object *unk4;
    unsigned char unk8;
};
void __fastcall FUN_00980BF0(State *) throw();
struct Compare
{
    int unk0, unk4;
    State state;
    int unk14, unk18;
    int FUN_009B73F0(GASValue *, GASValue *);

    __forceinline bool Less(GASValue *a, GASValue *b)
    {
        return FUN_009B73F0(a, b) < 0;
    }
};
struct Array
{
    GASValue **data;
    unsigned size;
};

static __forceinline void Swap(GASValue *&a, GASValue *&b)
{
    GASValue *temp = a;
    a = b;
    b = temp;
}

// Sorts the array with the supplied comparator, using insertion sort for small
// partitions.
// From src/ThirdParty_Scaleform/0x009B79E0_FUN_009B79E0.cpp
// FUNCTION: 0x009B79E0
void FUN_009B79E0(Array *a, Compare context, int end)
{
    if (!end)
        end = a->size;
    if (end < 2)
    {
        FUN_00980BF0(&context.state);
        return;
    }

    int stack[80];
    int *top = stack;
    int lo = 0;
    int left;
    for (;;)
    {
        left = lo;
        if (end - lo > 9)
        {
            int mid = (end - lo) / 2 + lo;
            Swap(a->data[left++], a->data[mid]);

            int right = end - 1;
            if (context.Less(a->data[right], a->data[left]))
                Swap(a->data[right], a->data[left]);
            if (context.Less(a->data[lo], a->data[left]))
                Swap(a->data[lo], a->data[left]);
            if (context.Less(a->data[right], a->data[lo]))
                Swap(a->data[right], a->data[lo]);

            for (;;)
            {
                do
                {
                    ++left;
                } while (context.Less(a->data[left], a->data[lo]));
                do
                {
                    --right;
                } while (context.Less(a->data[lo], a->data[right]));
                if (left > right)
                    break;
                Swap(a->data[left], a->data[right]);
            }
            Swap(a->data[lo], a->data[right]);

            if (right - lo > end - left)
            {
                top[0] = lo;
                top[1] = right;
                lo = left;
            }
            else
            {
                top[0] = left;
                top[1] = end;
                end = right;
            }
            top += 2;
            continue;
        }

        ++left;
        int j = lo;
        while (left < end)
        {
            while (context.Less(a->data[j + 1], a->data[j]))
            {
                Swap(a->data[j + 1], a->data[j]);
                if (j == lo)
                    break;
                --j;
            }
            j = left;
            ++left;
        }

        if (top <= stack)
            break;
        top -= 2;
        lo = top[0];
        end = top[1];
    }
    FUN_00980BF0(&context.state);
}

// Candidate for 0x009B9E50 FUN_009B9E50. Check: python tools/daocheck.py <this
// file>

#include "gfx/GMemory.h"
struct RefThing
{
    int pad[3];
    int *unkC;
    int *FUN_00419080();
};

// Stores a RefThing pointer at +0x34 and swaps the refcounted block at +0x30.
class RefHolder
{
  public:
    char pad0[0x30];
    int *unk30;
    RefThing *unk34;
    void FUN_009B9E50(RefThing *r);
};

// From src/ThirdParty_Scaleform/0x009B9E50_FUN_009B9E50.cpp
// FUNCTION: 0x009B9E50
void RefHolder::FUN_009B9E50(RefThing *r)
{
    unk34 = r;
    if (r)
    {
        int *p = r->FUN_00419080();
        int *old = unk30;
        if (old && --*old == 0)
            GMemory::Free(old);
        unk30 = p;
        return;
    }
    int *old = unk30;
    if (old && --*old == 0)
        GMemory::Free(old);
    unk30 = 0;
}
