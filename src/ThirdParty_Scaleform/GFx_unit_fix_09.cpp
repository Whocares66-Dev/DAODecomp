#include <stddef.h>
#include <new>
#include <windows.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
struct GASValue
{
    int data[4];
    GASValue(int *) throw();
    GASValue(const GASValue &) throw();
    static void *operator new(unsigned int n)
    {
        return GMemory::Alloc(n);
    }
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    void FreeTabStops() throw();
    __forceinline ~GFxTextParagraphFormat() throw()
    {
        FreeTabStops();
    }
};
// From src/ThirdParty_Scaleform/0x009A0890_FUN_009A0890.cpp
struct Holder
{
    char pad0[0x2a];
    unsigned short flags;
    void FUN_009A06C0(unsigned *value);
    void FUN_009A0890(unsigned *value);
};

// Clears or sets the holder's 0x40 flag based on the supplied value.
// FUNCTION: 0x009A0890
void Holder::FUN_009A0890(unsigned *value)
{
    if (value != 0 && *value > 0)
    {
        FUN_009A06C0(value);
        flags |= 0x40;
        return;
    }
    ((GFxTextParagraphFormat *)this)->FreeTabStops();
    flags &= 0xffbf;
}

// From src/ThirdParty_Scaleform/0x009A3F70_FUN_009A3F70.cpp
struct GASTextFormatCtorFunction
{
    void *vfunction13(int arg);
};

struct GASTextFormatObject
{
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    int unkC;
    int unk10;
    GASTextFormatObject(int arg) throw();
};

// FUNCTION: 0x009A3F70
void *GASTextFormatCtorFunction::vfunction13(int arg)
{
    GASTextFormatObject *p = (GASTextFormatObject *)GMemory::Alloc(0x88);
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASTextFormatObject(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009A5DC0_FUN_009A5DC0.cpp
struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad[2];
    Ops *ops;
};
struct Ptr
{
    Obj *p;
};
struct AutoPtr
{
    Obj *p;
    AutoPtr()
    {
    }
    ~AutoPtr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct Ctx
{
    void *p;
    unsigned char type;
};
class GASBitmapDataCtorFunction
{
  public:
    int pad[13];
    GASBitmapDataCtorFunction(Ctx *) throw();
};
class GASBitmapDataProto
{
  public:
    int pad[20];
    GASBitmapDataProto(int *, int, int) throw();
};
struct Unknown980BD0
{
    void FUN_00980BD0(int, unsigned char);
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned);
struct Table
{
    void FUN_00928250(void *);
};
struct ValueStorage
{
    int pad[4];
};

struct Value_9A5DC0
{
    unsigned char type;
    int a, b, c;
    void FUN_00983360();
};
struct Manager
{
    char pad[16];
    void *vtable;
};
struct Context
{
    Ptr *FUN_00939640(const AutoPtr &, unsigned) throw();
    char pad[0x88];
    int unk88;
    char pad8c[0x1e4];
    Table table;
    char pad274[0x18];
    Manager *manager;
};
struct Pair
{
    int *key;
    Ptr *value;
};

__forceinline GASBitmapDataProto *BuildProto(GASBitmapDataProto *p, int *ctx, int parent, int result)
{
    return new (p) GASBitmapDataProto(ctx, parent, result);
}
// Creates and registers the bitmap data constructor and prototype.
// FUNCTION: 0x009A5DC0
Unknown980BD0 *FUN_009A5DC0(Unknown980BD0 *result, Context *context)
{
    int key;
    Ptr p;
    union {
        Value_9A5DC0 v;
        struct
        {
            Ctx ctx;
            Pair pair;
        } data;
    } u;
    *(void *volatile *)&u.data.ctx.p = context;
    u.data.ctx.type = 8;
    GASBitmapDataCtorFunction *ctor = (GASBitmapDataCtorFunction *)GMemory::Alloc(0x34);
    if (ctor)
    {
        ctor->pad[1] = 0x56471e89;
        ctor->pad[2] = 0x9fe1234a;
        ctor = new (ctor) GASBitmapDataCtorFunction(&u.data.ctx);
    }
    else
        ctor = 0;
    result->FUN_00980BD0((int)ctor, 0);
    GASBitmapDataProto *proto = (GASBitmapDataProto *)GMemory::Alloc(0x50);
    proto = proto ? (proto->pad[1] = 0x56471e89, proto->pad[2] = 0x9fe1234a,
                     BuildProto(proto, (int *)&u.data.ctx, (int)context->FUN_00939640(AutoPtr(), 1)->p, (int)result))
                  : 0;
    if (proto)
        ((Obj *)proto)->ops->add((Obj *)proto);
    p.p = (Obj *)proto;
    key = 0x1e;
    u.data.pair.key = &key;
    u.data.pair.value = &p;
    context->table.FUN_00928250(&u.data.pair);
    if (p.p)
        p.p->ops->release(p.p, 0);
    char flag = 0;
    ValueStorage temp;
    typedef void(__thiscall * Call)(void *, Value_9A5DC0 *, int *, void *, char *);
    Context *saved = context;
    void *vt = saved->manager->vtable;
call_again:
    ((Call) * (void **)((char *)vt + 0x30))(&saved->manager->vtable, &u.v, &saved->unk88,
                                            ::new (&temp) GASValue((int *)result), &flag);
    if (((Value_9A5DC0 *)&temp)->type >= 5)
        ((Value_9A5DC0 *)&temp)->FUN_00983360();
    if (proto)
        ((Obj *)proto)->ops->release((Obj *)proto, 0);
    return result;
}

// From src/ThirdParty_Scaleform/0x009ABDD0_FUN_009ABDD0.cpp
class GFxTextFormat
{
  public:
    char pad[0x2c];
    GFxTextParagraphFormat paragraph;
    ~GFxTextFormat() throw();
};
struct RefData
{
    int a, b;
    volatile LONG refs;
};
struct RefPtr
{
    RefData *p;
    RefPtr(const RefPtr &x) throw() : p(x.p)
    {
        InterlockedExchangeAdd(&p->refs, 1);
    }
};
struct Handle
{
    int a;
    RefData *volatile p;
    unsigned hash;
};
void __fastcall FUN_009A90C0(Handle *, void *, int, RefPtr);
struct Entry
{
    int a, b, c;
    GFxTextFormat *value;
    int d;
};
struct Data
{
    int count;
    volatile unsigned mask;
    int pad;
    Entry entries[1];
};
static struct
{
    Data *data;
    int FUN_009AA900(const Handle &, unsigned);
    void FUN_009AAE40(const Handle *);
    // Finds and frees a format associated with the given key.
    // FUNCTION: 0x009ABDD0
    void FUN_009ABDD0(int n, const RefPtr &p)
    {
        Handle key;
        ((void(__thiscall *)(Handle *, int, RefPtr))FUN_009A90C0)(&key, n, p);
        if (data)
        {
            unsigned index = data->mask & key.hash;
            int i = FUN_009AA900(key, index);
            if (i >= 0)
            {
                Entry *e = &data->entries[i];
                if (e && &e->value)
                {
                    GFxTextFormat *v = e->value;
                    if (v)
                    {
                        v->paragraph.GFxTextParagraphFormat::~GFxTextParagraphFormat();
                        v->~GFxTextFormat();
                        GMemory::Free(v);
                    }
                    FUN_009AAE40(&key);
                }
            }
        }
        RefData *q = key.p;
        if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0)
            GMemory::Free(q);
    }
} table;

static void invoke(int n, const RefPtr &p)
{
    table.FUN_009ABDD0(n, p);
}
__declspec(selectany) void (*keep_9ABDD0)(int, const RefPtr &) = invoke;

// From src/ThirdParty_Scaleform/0x009AE560_FUN_009AE560.cpp
struct GASStyleSheetObject
{
    int pad0;
    unsigned unk4;
    unsigned unk8;
    GASStyleSheetObject(int value) throw();
};
__forceinline void *Allocate(unsigned n) throw()
{
    void *p = GMemory::Alloc(n);
    if (p)
    {
        ((int *)p)[1] = 0x56471e89;
        ((int *)p)[2] = 0x9fe1234a;
    }
    return p;
}
struct GASStyleSheetCtorFunction
{
    int pad[0x34 / 4];
    static void *operator new(unsigned n) throw()
    {
        return Allocate(n);
    }
    static void operator delete(void *) throw();
    GASStyleSheetCtorFunction(int) throw();
    GASStyleSheetObject *vfunction13(int value);
};

// FUNCTION: 0x009AE560
GASStyleSheetObject *GASStyleSheetCtorFunction::vfunction13(int value)
{
    GASStyleSheetObject *p = (GASStyleSheetObject *)GMemory::Alloc(0x34);
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASStyleSheetObject(value);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009AE590_FUN_009AE590.cpp
struct Object_9AE590;
struct Ops_9AE590
{
    void(__thiscall *add)(Object_9AE590 *);
    void(__fastcall *release)(Object_9AE590 *, int);
};
struct Object_9AE590
{
    int unk0, unk4;
    Ops_9AE590 *ops;
};
struct Ptr_9AE590
{
    Object_9AE590 *p;
    ~Ptr_9AE590() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct FnRef_9AE590
{
    Object_9AE590 *p;
    void *unk4;
    unsigned char flags;
    void FUN_00980E00(const FnRef_9AE590 *, unsigned char) throw();
};
struct State_9AE590
{
    int a, b;
    unsigned char flags;
};
void __fastcall FUN_00980BF0(State_9AE590 *);
struct Value_9AE590
{
    unsigned char type;
    char pad[15];
    void FUN_00983360();
};
struct ValueStorage_9AE590
{
    int a, b, c, d;
};
struct GASStyleSheetProto
{
    int pad[0x50 / 4];
    static void *operator new(unsigned n) throw()
    {
        return Allocate(n);
    }
    static void operator delete(void *) throw();
    GASStyleSheetProto(int *, int, int) throw();
};
Ptr_9AE590 *__fastcall FUN_00939640(void *, void *, Ptr_9AE590 *, unsigned);
void __fastcall FUN_00928250(void *, void *, void *);
struct Context_9AE590
{
    char pad[0x94];
    int unk94;
    char pad98[0x1d8];
    int unk270;
    Ptr_9AE590 *FUN_00939640(Ptr_9AE590 *, unsigned) throw();
    __forceinline Object_9AE590 *Get(unsigned key, const Ptr_9AE590 &tmp = Ptr_9AE590()) throw()
    {
        return FUN_00939640((Ptr_9AE590 *)&tmp, key)->p;
    }
};
struct Args_9AE590
{
    int *a;
    Object_9AE590 **b;
};
struct Dispatch_9AE590
{
    char pad[0x30];
    void(__thiscall *call)(void *, int *, int *, void *, bool *);
};
// Creates and registers the StyleSheet constructor and prototype.
// FUNCTION: 0x009AE590
Unknown980BD0 *__cdecl FUN_009AE590(Unknown980BD0 *out, Context_9AE590 *context)
{
    unsigned used = 0;
    struct Init
    {
        int context;
        unsigned char type;
    } init;
    init.context = (int)context;
    init.type = 8;
    GASStyleSheetCtorFunction *ctor = new GASStyleSheetCtorFunction((int)&init);
    out->FUN_00980BD0((int)ctor, 0);
    GASStyleSheetProto *proto = new GASStyleSheetProto((int *)&init, (int)context->Get(1), (int)out);
    Object_9AE590 *obj = (Object_9AE590 *)proto;
    if (obj)
        obj->ops->add(obj);
    Object_9AE590 *copy = obj;
    int key = 0x21;
    Args_9AE590 args = {&key, &copy};
    ((void(__thiscall *)(void *, void *))FUN_00928250)(&context->unk270, &args);
    if (copy)
        copy->ops->release(copy, 0);
    FnRef_9AE590 state;
    state.FUN_00980E00((FnRef_9AE590 *)((char *)context->Get(10) + 0x3c), 0);
    void *target = (char *)state.p + 0x10;
    bool flag = false;
    void(__thiscall * *slot)(void *, int *, int *, void *, bool *) = &(*(Dispatch_9AE590 *volatile *)target)->call;
    ValueStorage_9AE590 tmp;
    (*slot)(target, (int *)&init, &context->unk94, ::new (&tmp) GASValue((int *)out), &flag);
    if (((Value_9AE590 *)&tmp)->type >= 5)
        ((Value_9AE590 *)&tmp)->FUN_00983360();
    FUN_00980BF0((State_9AE590 *)&state);
    if (obj)
        obj->ops->release(obj, 0);
    return out;
}

// From src/ThirdParty_Scaleform/0x009B2C90_FUN_009B2C90.cpp
#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    double number;
    int rest;
    double FUN_00983A20(void *);
    void FUN_00983360();
};
#pragma pack(pop)
struct GASFnCall
{
    int pad0[6];
    int unk18;
    void ThisPtrError(const char *, int, int);
};
bool __fastcall FUN_00982E20(void *, void *, int);
typedef Value *(__thiscall *GetValue)(void *, Value *);
// Converts the wrapped value to a number and stores it in the result.
// FUNCTION: 0x009B2C90
void FUN_009B2C90(GASFnCall *self)
{
    if (!((bool(__thiscall *)(void *, int))FUN_00982E20)(self, 9))
    {
        self->ThisPtrError("Number", 0, 0);
        return;
    }
    void **p = (void **)self;
    void *object = p[2] ? (char *)p[2] - 16 : 0;
    Value temp;
    double number = ((GetValue *)(*(void **)object))[2](object, &temp)->FUN_00983A20(p[6]);
    Value *result = (Value *)p[1];
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->number = number;
    if (temp.type >= 5)
        temp.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x009B41E0_FUN_009B41E0.cpp
class ScaleformStringRef
{
  public:
    int GetLengthCached();
};
void __fastcall FUN_009808A0(int *);
void __fastcall FUN_00983360(void *);
struct Context_9B6390;
struct Visitor;
struct Value_9B6230
{
    unsigned char type;
    char pad[3];
    int data;
    void FUN_00983360();
    void FUN_00983480(const Value_9B6230 *);
};
void __fastcall FUN_00983480(Value_9B6230 *, void *, const Value_9B6230 *);
struct GASStringNode
{
    const char *text;
    void *manager;
    GASStringNode *lower;
};
struct GASString
{
    GASStringNode *node;
};
int FUN_009B5DE0(const GASString *);
struct GASContext
{
    char pad[0x238];
    GASString unk238;
};
struct GASValueContext
{
    GASContext *context;
    unsigned char type;
};
class GASObject
{
  public:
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
    virtual bool f11(GASValueContext *, GASString *, Value_9B6230 *);
    virtual void f12();
    virtual void f13();
    virtual bool GetMemberRaw(GASValueContext *, GASString *, Value_9B6230 *);
    bool GetMemberRaw(int *, int *, unsigned char *);
    void VisitMembers(Context_9B6390 *, Visitor *, unsigned);
    char pad[0x20];
    union {
        Value_9B6230 **unk24;
        void **values;
    };
    union {
        unsigned int unk28;
        unsigned count;
    };
};
class GASStringObject : public GASObject
{
  public:
    bool FUN_009B41E0(int *, int *, unsigned char *);
};
// Checks a string property and supplies its length when needed.
// FUNCTION: 0x009B41E0
bool GASStringObject::FUN_009B41E0(int *a, int *b, unsigned char *out)
{
    int *p = (int *)(*a + 0x238);
    bool eq;
    if (((unsigned char *)a)[4] > 6)
        eq = *p == *b;
    else
    {
        if (((int *)*b)[2] == 0)
            FUN_009808A0((int *)*b);
        eq = ((int *)*p)[2] == ((int *)*b)[2];
    }
    if (eq)
    {
        if (!GASObject::GetMemberRaw(a, b, out) || *out == 10)
        {
            int n = ((ScaleformStringRef *)((char *)this + 0x20))->GetLengthCached();
            if (*out >= 5)
                FUN_00983360(out);
            *out = 4;
            *(int *)(out + 4) = n;
        }
        return true;
    }
    if (GASObject::GetMemberRaw(a, b, out))
        return true;
    return false;
}

// From src/ThirdParty_Scaleform/0x009B5ED0_FUN_009B5ED0.cpp
struct Owner
{
    int pad0[13];
    GASValue **items;
    unsigned int count;
    __forceinline GASValue *&At(unsigned int i)
    {
        return items[i];
    }
    void FUN_009B5ED0();
};
// Copies each non-null item into a newly allocated object.
// FUNCTION: 0x009B5ED0
void Owner::FUN_009B5ED0()
{
    for (unsigned int i = 0; i < count; ++i)
    {
        if (At(i))
            At(i) = new GASValue(*At(i));
    }
}

// From src/ThirdParty_Scaleform/0x009B6230_FUN_009B6230.cpp
class GASArrayObject : public GASObject
{
  public:
    bool vfunction14(GASValueContext *, GASString *, Value_9B6230 *);
    void FUN_009B6390(Context_9B6390 *, Visitor *, unsigned);
    __forceinline bool GetNamed(GASValueContext *context, GASString *name, Value_9B6230 *result)
    {
        GASString *key = &context->context->unk238;
        bool equal;
        if (context->type > 6)
            equal = key->node == name->node;
        else
        {
            if (!name->node->lower)
                FUN_009808A0((int *)name->node);
            equal = key->node->lower == name->node->lower;
        }
        if (equal && (unk28 > 0 || !f11(context, name, 0)))
        {
            unsigned int n = unk28;
            if (result->type >= 5)
                result->FUN_00983360();
            result->data = n;
            result->type = 4;
            return true;
        }
        return GASObject::GetMemberRaw(context, name, result);
    }
};
// Retrieves an array element or delegates a property lookup.
// FUNCTION: 0x009B6230
bool GASArrayObject::vfunction14(GASValueContext *context, GASString *name, Value_9B6230 *result)
{
    int index = FUN_009B5DE0(name);
    if (index >= 0)
    {
        if (index < (int)unk28 && unk24[index])
            result->FUN_00983480(unk24[index]);
        else
        {
            result->FUN_00983360();
            result->type = 0;
        }
        return true;
    }
    return GetNamed(context, name, result);
}

// From src/ThirdParty_Scaleform/0x009B6390_FUN_009B6390.cpp
int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct FUN_009804B0Receiver
{
    RefObj *FUN_009804B0(const char *);
};
struct ContextData
{
    char pad[0x210];
    RefObj *entries[8];
    char pad2[0xc];
    FUN_009804B0Receiver receiver;
};
__forceinline RefObj *lookup(char *base, const char *text)
{
    return ((FUN_009804B0Receiver *)(base + 0x22c))->FUN_009804B0(text);
}
struct Context_9B6390
{
    ContextData *data;
};
struct Visitor
{
    virtual void unused();
    virtual void Visit(RefObj **, void *, int);
};
// Visits populated array entries after visiting the base object.
// FUNCTION: 0x009B6390
void GASArrayObject::FUN_009B6390(Context_9B6390 *context, Visitor *visitor, unsigned flags)
{
    GASObject::VisitMembers(context, visitor, flags);
    unsigned count = this->count;
    unsigned limit = 8;
    if (count <= 7)
        limit = count;
    unsigned i = 0;
    for (; i < limit; ++i)
    {
        if (values[i])
            visitor->Visit(&context->data->entries[i], values[i], 0);
    }
    for (; i < count; ++i)
    {
        if (values[i])
        {
            unsigned offset = i * sizeof(void *);
            char text[20];
            FUN_0090B0D0(text, 20, "%d", i);
            void **slot = (void **)((char *)values + offset);
            RefObj *ref = lookup((char *)context->data + 0x10, text);
            ++ref->refs;
            visitor->Visit(&ref, *slot, 0);
            RefObj *p = ref;
            --p->refs;
            if (p->refs == 0)
                p->FUN_009802B0();
        }
    }
}
