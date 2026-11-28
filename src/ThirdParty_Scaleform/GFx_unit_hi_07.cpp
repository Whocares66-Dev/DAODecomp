#include <stddef.h>
#include <string.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
namespace GMemory
{
void *__stdcall Alloc(unsigned) throw();
}
struct RefObj
{
    int unk0[3];
    int refs;
    void FUN_009802B0() throw();
};
struct GASEnvironment;
struct Entry : RefObj
{
};
struct GString
{
    Entry *p;
    GString() throw()
    {
    }
    const GString &Init(Entry *x)
    {
        p = x;
        ++x->refs;
        return *this;
    }
    GString(const GString &s) throw() : p(s.p)
    {
    }
    GString(Entry *x) throw() : p(x)
    {
        ++p->refs;
    }
    void Release() const
    {
        Entry *r = p;
        if (--r->refs == 0)
            r->FUN_009802B0();
    }
};
struct ValueEx : GASValue
{
    ValueEx()
    {
    }
    const ValueEx &SetType(unsigned char t)
    {
        type = t;
        return *this;
    }
    const ValueEx &Init(const int *s)
    {
        type = 5;
        Entry *p = *(Entry **)s;
        data0 = (int)p;
        ++p->refs;
        return *this;
    }
    const ValueEx &InitNumber(double x)
    {
        *(double *)&data0 = x;
        return *this;
    }
    const ValueEx &Init(double x)
    {
        *(double *)&data0 = x;
        type = 3;
        return *this;
    }
    const ValueEx &Init(bool b)
    {
        *(bool *)&data0 = b;
        type = 2;
        return *this;
    }
    ValueEx(const int *s)
    {
        type = 5;
        Entry *p = *(Entry **)s;
        data0 = (int)p;
        ++p->refs;
    }
    ValueEx(double x) throw()
    {
        *(double *)&data0 = x;
        type = 3;
    }
    ValueEx(bool b) throw()
    {
        *(bool *)&data0 = b;
        type = 2;
    }
    void Release() const
    {
        if (type >= 5)
            const_cast<ValueEx *>(this)->FUN_00983360();
    }
    int *FUN_00983980(int *, GASEnvironment *, int) const;
    double FUN_00983A20(GASEnvironment *) const throw();
    bool FUN_00982F20(GASEnvironment *) const throw();
    void FUN_00984200(void *);
};
struct PropFlags
{
    unsigned char flags;
    PropFlags() throw()
    {
    }
    const PropFlags &Init()
    {
        flags = 0;
        return *this;
    }
};
typedef void(__thiscall *Setter)(GASObjectInterface *, GASEnvironment *, const GString &, const GASValue &,
                                 const PropFlags &);
struct RefOps
{
    void(__thiscall *add)(void *);
    void(__fastcall *release)(void *, int);
};
struct GASTextFormatObject
{
    int unk0, unk4;
    RefOps *unk8;
    int unkC;
    int iface[2];
    GASTextFormatObject(GASEnvironment *) throw();
};
struct State
{
    int unk0;
    ValueEx *result;
    GASObjectInterface *obj;
    int unkC, unk10, unk14;
    GASEnvironment *env;
    int count;
    ValueEx *FUN_00983430(unsigned) throw();
};
struct Store
{
    Entry *FUN_00980310(const char *, int, unsigned) throw();
};
struct Context
{
    int pad[0x22c / 4];
    Store store;
};
struct Env
{
    int pad[0x78 / 4];
    char *context;
};
struct GStringContext
{
    GString FUN_0091FA80(const char *) throw();
};
static __forceinline const GString &CreateKey(GStringContext *sc, GString *out, const char *key)
{
    return *new (out) GString(sc->FUN_0091FA80(key));
}
static __forceinline Entry *InternKey(GStringContext *sc, const char *key)
{
    Context *context = (Context *)(*(char **)sc + 0x10);
    int len = strlen(key);
    return context->store.FUN_00980310(key, len, 0);
}
static __forceinline Entry *InternNumberKey(GStringContext *sc, const char *key, GASValue &v)
{
    Context *context = (Context *)(*(char **)sc + 0x10);
    int len = strlen(key);
    v.type = 3;
    return context->store.FUN_00980310(key, len, 0);
}
typedef void (GASObjectInterface::*MemberSetter)(GASEnvironment *, const GString &, const GASValue &,
                                                 const PropFlags &);
static __forceinline MemberSetter ReadSetter(Setter *slot)
{
    union {
        Setter direct;
        MemberSetter member;
    } u;
    u.direct = *slot;
    return u.member;
}
static __forceinline void SetProperty(GASObjectInterface *obj, GASEnvironment *env, const GString &key,
                                      const GASValue &value, const PropFlags &flags)
{
    (obj->*ReadSetter(*(Setter **)obj + 4))(env, key, value, flags);
    key.Release();
    ((const ValueEx &)value).Release();
}
static __forceinline void InitializeProperties(GASTextFormatObject *obj, State *state)
{
    PropFlags flags0;
    ValueEx v0;
    GString key0;
    PropFlags flags1;
    ValueEx v1;
    GString key1;
    PropFlags flags2;
    ValueEx v2;
    GString key2;
    PropFlags flags3;
    ValueEx v3;
    GString key3;
    PropFlags flags4;
    ValueEx v4;
    GString key4;
    PropFlags flags5;
    ValueEx v5;
    GString key5;
    PropFlags flags6;
    ValueEx v6;
    GString key6;
    PropFlags flags7;
    ValueEx v7;
    GString key7;
    PropFlags flags8;
    ValueEx v8;
    GString key8;
    PropFlags flags9;
    ValueEx v9;
    GString key9;
    PropFlags flags10;
    ValueEx v10;
    GString key10;
    PropFlags flags11;
    ValueEx v11;
    GString key11;
    PropFlags flags12;
    ValueEx v12;
    GString key12;
    if (state->count >= 1)
    {
        GStringContext *env = (GStringContext *)&((Env *)state->env)->context;
        GASObjectInterface *iface = (GASObjectInterface *)&obj->iface;
        GString str0;
        (iface->*ReadSetter(*(Setter **)iface + 4))(
            state->env, key0.Init(InternKey(env, "font")),
            v0.Init(state->FUN_00983430(0)->FUN_00983980((int *)&str0, state->env, -1)), flags0.Init());
        key0.Release();
        v0.Release();
        str0.Release();
        if (state->count < 2)
            goto done;
        (iface->*ReadSetter(*(Setter **)iface + 4))(state->env, key1.Init(InternNumberKey(env, "size", v1)),
                                                    v1.InitNumber(state->FUN_00983430(1)->FUN_00983A20(state->env)),
                                                    flags1.Init());
        key1.Release();
        v1.Release();
        if (state->count < 3)
            goto done;
        flags2.Init();
        v2.InitNumber(state->FUN_00983430(2)->FUN_00983A20(state->env));
        Setter *setter2 = *(Setter **)iface;
        v2.SetType(3);
        setter2 += 4;
        (iface->*ReadSetter(setter2))(state->env, CreateKey(env, &key2, "color"), v2, flags2);
        key2.Release();
        v2.Release();
        if (state->count < 4)
            goto done;
        flags3.Init();
        bool b3 = state->FUN_00983430(3)->FUN_00982F20(state->env);
        Setter *setter3 = *(Setter **)iface;
        v3.Init(b3);
        setter3 += 4;
        (iface->*ReadSetter(setter3))(state->env, CreateKey(env, &key3, "bold"), v3, flags3);
        key3.Release();
        v3.Release();
        if (state->count < 5)
            goto done;
        flags4.Init();
        bool b4 = state->FUN_00983430(4)->FUN_00982F20(state->env);
        Setter *setter4 = *(Setter **)iface;
        v4.Init(b4);
        setter4 += 4;
        (iface->*ReadSetter(setter4))(state->env, CreateKey(env, &key4, "italic"), v4, flags4);
        key4.Release();
        v4.Release();
        if (state->count < 6)
            goto done;
        flags5.Init();
        bool b5 = state->FUN_00983430(5)->FUN_00982F20(state->env);
        Setter *setter5 = *(Setter **)iface;
        v5.Init(b5);
        setter5 += 4;
        (iface->*ReadSetter(setter5))(state->env, CreateKey(env, &key5, "underline"), v5, flags5);
        key5.Release();
        v5.Release();
        if (state->count < 7)
            goto done;
        GString str6;
        flags6.Init();
        v6.Init(state->FUN_00983430(6)->FUN_00983980((int *)&str6, state->env, -1));
        Setter *setter6 = *(Setter **)iface + 4;
        (iface->*ReadSetter(setter6))(state->env, CreateKey(env, &key6, "url"), v6, flags6);
        key6.Release();
        v6.Release();
        str6.Release();
        if (state->count < 8)
            goto done;
        GString str7;
        flags7.Init();
        v7.Init(state->FUN_00983430(7)->FUN_00983980((int *)&str7, state->env, -1));
        Setter *setter7 = *(Setter **)iface + 4;
        (iface->*ReadSetter(setter7))(state->env, CreateKey(env, &key7, "target"), v7, flags7);
        key7.Release();
        v7.Release();
        str7.Release();
        if (state->count < 9)
            goto done;
        GString str8;
        flags8.Init();
        v8.Init(state->FUN_00983430(8)->FUN_00983980((int *)&str8, state->env, -1));
        Setter *setter8 = *(Setter **)iface + 4;
        (iface->*ReadSetter(setter8))(state->env, CreateKey(env, &key8, "align"), v8, flags8);
        key8.Release();
        v8.Release();
        str8.Release();
        if (state->count < 10)
            goto done;
        flags9.Init();
        v9.InitNumber(state->FUN_00983430(9)->FUN_00983A20(state->env));
        Setter *setter9 = *(Setter **)iface;
        v9.SetType(3);
        setter9 += 4;
        (iface->*ReadSetter(setter9))(state->env, CreateKey(env, &key9, "leftMargin"), v9, flags9);
        key9.Release();
        v9.Release();
        if (state->count < 11)
            goto done;
        flags10.Init();
        v10.InitNumber(state->FUN_00983430(10)->FUN_00983A20(state->env));
        Setter *setter10 = *(Setter **)iface;
        v10.SetType(3);
        setter10 += 4;
        (iface->*ReadSetter(setter10))(state->env, CreateKey(env, &key10, "rightMargin"), v10, flags10);
        key10.Release();
        v10.Release();
        if (state->count < 12)
            goto done;
        flags11.Init();
        v11.InitNumber(state->FUN_00983430(11)->FUN_00983A20(state->env));
        Setter *setter11 = *(Setter **)iface;
        v11.SetType(3);
        setter11 += 4;
        (iface->*ReadSetter(setter11))(state->env, CreateKey(env, &key11, "indent"), v11, flags11);
        key11.Release();
        v11.Release();
        if (state->count < 13)
            goto done;
        flags12.Init();
        v12.InitNumber(state->FUN_00983430(12)->FUN_00983A20(state->env));
        Setter *setter12 = *(Setter **)iface;
        v12.SetType(3);
        setter12 += 4;
        (iface->*ReadSetter(setter12))(state->env, CreateKey(env, &key12, "leading"), v12, flags12);
        key12.Release();
        v12.Release();
    }
done:;
}
typedef int(__thiscall *TypeGetter)(GASObjectInterface *);
typedef int (GASObjectInterface::*MemberTypeGetter)();
static __forceinline MemberTypeGetter ReadTypeGetter(TypeGetter *slot)
{
    union {
        TypeGetter direct;
        MemberTypeGetter member;
    } u;
    u.direct = *slot;
    return u.member;
}
typedef bool(__thiscall *Checker)(GASObjectInterface *);
typedef bool (GASObjectInterface::*MemberChecker)();
static __forceinline MemberChecker ReadChecker(Checker *slot)
{
    union {
        Checker direct;
        MemberChecker member;
    } u;
    u.direct = *slot;
    return u.member;
}
// Constructs a text format object and initializes its properties from
// arguments.
// From src/ThirdParty_Scaleform/0x009A3150_FUN_009A3150.cpp
// FUNCTION: 0x009A3150
void FUN_009A3150(State *state)
{
    GASTextFormatObject *obj;
    if (state->obj && (*(TypeGetter **)state->obj)[2](state->obj) == 30 && !(*(Checker **)state->obj)[18](state->obj))
    {
        GASTextFormatObject *p = state->obj ? (GASTextFormatObject *)((char *)state->obj - 16) : 0;
        if (p)
            p->unk8->add(p);
        obj = p;
    }
    else
    {
        void *mem = GMemory::Alloc(0x88);
        if (mem)
        {
            ((int *)mem)[1] = 0x56471e89;
            ((int *)mem)[2] = 0x9fe1234a;
        }
        GASTextFormatObject *created = mem ? new (mem) GASTextFormatObject(state->env) : 0;
        obj = created;
    }
    InitializeProperties(obj, state);
done:
    state->result->FUN_00984200(obj);
    if (obj)
        obj->unk8->release(obj, 0);
}

#include <windows.h>
struct RefCounted
{
    int unk0;
    int unk4;
    LONG unk8;
};
struct Value
{
    int unk0;
    int unk4;
    RefCounted *unk8;
    int unkC;
    int unk10;
};
// Copies a value and increments its referenced object's count.
// From src/ThirdParty_Scaleform/0x009A9CE0_FUN_009A9CE0.cpp
// FUNCTION: 0x009A9CE0
Value *__fastcall FUN_009A9CE0(Value *self, void *, const Value *other)
{
    self->unk0 = other->unk0;
    self->unk4 = other->unk4;
    self->unk8 = other->unk8;
    InterlockedExchangeAdd(&self->unk8->unk8, 1);
    self->unkC = other->unkC;
    self->unk10 = other->unk10;
    return self;
}

#include <windows.h>
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory
{
void __stdcall Free(void *);
}
struct StringData
{
    int unk0, unk4;
    LONG refs;
    char text[1];
};
struct StringHolder
{
    StringData *p;
    void FUN_0090F610(const char *, unsigned);
    bool FUN_0091F8C0(const char *);
};
int **__fastcall FUN_0090F280(int **);
struct Token
{
    int unk0;
    const char *text;
    unsigned len;
};
struct Args
{
    int unk0;
    unsigned count;
};
template <class T> class TextStyleParserHandler
{
  public:
    void FUN_009A9190(void *, Args *);
    void FUN_009A9D20(void *, Args *);
    void FUN_009A9220(void *, Args *);
    void FUN_009A9330(void *, Args *);
    void FUN_009A9E10(void *, Args *);
    void FUN_009A9EF0(void *, Args *);
    void FUN_009A9FD0(void *, Args *);
    void FUN_009A93B0(void *, Args *);
    void FUN_009A9450(void *, Args *);
    void FUN_009A9500(void *, Args *);
    void FUN_009AA0B0(void *, Args *);
    void FUN_009AA230(void *, Args *);
    void FUN_009A95B0(void *, Args *);

    void FUN_009AA9E0(Token *, Args *, void *);
};
// Dispatches a parsed text style property to its handler.
// From src/ThirdParty_Scaleform/0x009AA9E0_FUN_009AA9E0.cpp
// FUNCTION: 0x009AA9E0
template <> void TextStyleParserHandler<char>::FUN_009AA9E0(Token *token, Args *args, void *out)
{
    StringHolder s;
    FUN_0090F280((int **)&s);
    s.FUN_0090F610(token->text, token->len);
    if (args->count < 1)
    {
        StringData *p = s.p;
        switch (InterlockedExchangeAdd(&p->refs, -1))
        {
        case 1:
            GMemory::Free(p);
        }
        return;
    }
    {
        if (!strcmp(s.p->text, "color"))
            FUN_009A9190(out, args);
        else if (s.FUN_0091F8C0("display"))
            FUN_009A9D20(out, args);
        else if (s.FUN_0091F8C0("font-family"))
            FUN_009A9220(out, args);
        else if (s.FUN_0091F8C0("font-size"))
            FUN_009A9330(out, args);
        else if (s.FUN_0091F8C0("font-style"))
            FUN_009A9E10(out, args);
        else if (s.FUN_0091F8C0("font-weight"))
            FUN_009A9EF0(out, args);
        else if (s.FUN_0091F8C0("kerning"))
            FUN_009A9FD0(out, args);
        else if (s.FUN_0091F8C0("letter-spacing"))
            FUN_009A93B0(out, args);
        else if (s.FUN_0091F8C0("margin-left"))
            FUN_009A9450(out, args);
        else if (s.FUN_0091F8C0("margin-right"))
            FUN_009A9500(out, args);
        else if (s.FUN_0091F8C0("text-align"))
            FUN_009AA0B0(out, args);
        else if (s.FUN_0091F8C0("text-decoration"))
            FUN_009AA230(out, args);
        else if (s.FUN_0091F8C0("text-indent"))
            FUN_009A95B0(out, args);
    }
    StringData *p = s.p;
    _ReadWriteBarrier();
    switch (InterlockedExchangeAdd(&p->refs, -1))
    {
    case 1:
        GMemory::Free(p);
    }
}

#include <windows.h>
#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct Data
{
    unsigned length, capacity;
    volatile LONG refs;
};
typedef struct
{
    Data *data;
    void FUN_0090F320(const char *, unsigned);
} StringTemp;
static struct
{
    void FUN_009ABDD0(int, StringTemp *);
    // Constructs a temporary string and passes it to the wrapped operation.
    // From src/ThirdParty_Scaleform/0x009ABE90_FUN_009ABE90.cpp
    // FUNCTION: 0x009ABE90
    void FUN_009ABE90(int a, const char *s, unsigned len)
    {
        unsigned n = len;
        if (n == (unsigned)-1)
            n = strlen(s);
        StringTemp *temp = (StringTemp *)&len;
        temp->FUN_0090F320(s, n);
        FUN_009ABDD0(a, temp);
        Data *p = temp->data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
} object;
void use(int a, const char *s, unsigned n)
{
    object.FUN_009ABE90(a, s, n);
}

#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct GValue
{
    int type;
    int pad;
    double number;
};
struct RefData;
struct GInterface
{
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
    virtual void f2c(const char *, GValue *, int);
};
struct GRef
{
    int a, b;
    LONG refs;
};
struct RefData
{
    GRef *p;
};
struct RCPtr
{
    int *p;
    void FUN_0090F6E0(const char *);
    void FUN_0090F880(const RefData &);
    void FUN_0090F970(const char *);
};
struct GData
{
    GInterface *iface;
    char pad[0x10];
    RefData name;
    char pad18[8];
    RCPtr text;
};
int **__fastcall FUN_0090F280(int **);
struct RefArg
{
    RefData *p;
};
bool __fastcall FUN_0094E4C0(int *, RefArg);
namespace _anon_2DF6E4B4
{
class LangBarLoader
{
    char pad[0x38];
    GData *data;

  public:
    void FUN_009AEFD0(int, int, const char *, int);
};
} // namespace _anon_2DF6E4B4
// Reports a language bar load error and updates the script state.
// From src/ThirdParty_Scaleform/0x009AEFD0_FUN_009AEFD0.cpp
// FUNCTION: 0x009AEFD0
void _anon_2DF6E4B4::LangBarLoader::FUN_009AEFD0(int a, int b, const char *message, int d)
{
    data->text.FUN_0090F6E0("Error in loading language bar from ");
    data->text.FUN_0090F880(data->name);
    if (data->iface)
    {
        RefData ref;
        FUN_0090F280((int **)&ref);
        RefArg arg = {&ref};
        FUN_0094E4C0((int *)data->iface, arg);
        data->text.FUN_0090F970(" at ");
        data->text.FUN_0090F880(ref);
        GValue value;
        value.number = -1.0;
        value.type = 3;
        data->iface->f2c("_global.gfx_ime_lang_bar_state", &value, 1);
        GRef *saved = ref.p;
        if (InterlockedExchangeAdd(&saved->refs, -1) - 1 == 0)
            GMemory::Free(saved);
    }
    data->text.FUN_0090F970(": ");
    data->text.FUN_0090F970(message);
}

struct Ref;
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefTarget *unk8;
};
struct Source
{
    void FUN_00939640(Ref **, int);
};
struct Input
{
    int pad0[30];
    Source *unk78;
};
class GASObject
{
  public:
    GASObject(int);
    void vfunction16(Source **, Ref *);
    int pad0[12];
};
class GASExternalInterface : public GASObject
{
  public:
    static int vftable;
    static int vftable_at_10;
    GASExternalInterface(Input *);
};
// Initializes an external interface from the input's source and releases the
// acquired reference.
// From src/ThirdParty_Scaleform/0x009CB7B0_FUN_009CB7B0.cpp
// FUNCTION: 0x009CB7B0
GASExternalInterface::GASExternalInterface(Input *input) : GASObject(0)
{
    *(int *)this = (int)&GASExternalInterface::vftable;
    *(int *)((char *)this + 0x10) = (int)&GASExternalInterface::vftable_at_10;
    Source **source = &input->unk78;
    (*source)->FUN_00939640((Ref **)&input, 0x1c);
    ((GASObject *)((char *)this + 0x10))->vfunction16(source, (Ref *)input);
    Ref *ref = (Ref *)input;
    if (ref)
        ref->unk8->unk4(ref, 0);
}

namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
template <class T> class GArrayDataBase
{
  public:
    T *data;
    unsigned size;
    unsigned capacity;
    GArrayDataBase() : data(0), size(0), capacity(0)
    {
    }
    void *operator new(unsigned int n)
    {
        return GMemory::Alloc(n);
    }
    void Resize(unsigned);
};
class GTextureImplNode
{
  public:
    char pad[0x14];
    bool unk14;
    char pad15[3];
    GArrayDataBase<void *> *unk18;
    void FUN_00A27730(void *);
};
// Adds a pointer to the node's stored collection.
// From src/ThirdParty_Scaleform/0x00A27730_FUN_00A27730.cpp
// FUNCTION: 0x00A27730
void GTextureImplNode::FUN_00A27730(void *value)
{
    if (unk18)
    {
        if (!unk14)
        {
            GArrayDataBase<void *> *a = new GArrayDataBase<void *>;
            unk18 = a;
            if (!a)
                return;
            unsigned n = a->size + 1;
            a->Resize(n);
            a->data[n - 1] = value;
            unk14 = true;
        }
        GArrayDataBase<void *> *a = unk18;
        unsigned n = a->size + 1;
        a->Resize(n);
        a->data[n - 1] = value;
    }
    else
        unk18 = (GArrayDataBase<void *> *)value;
}
