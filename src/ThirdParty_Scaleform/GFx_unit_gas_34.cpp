#include <new>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include "gfx/GMemory.h"

// From src/ThirdParty_Scaleform/0x009A3FA0_FUN_009A3FA0.cpp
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
struct TempPtr
{
    Obj *p;
    TempPtr() throw()
    {
    }
    Obj *Fetch(void *, unsigned) throw();
    operator Obj *() const throw()
    {
        return p;
    }
    ~TempPtr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct Ctx
{
    void *p;
    unsigned char kind;
};
struct GASTextFormatCtorFunction
{
    int pad[13];
    GASTextFormatCtorFunction(Ctx *) throw();
    static void *operator new(unsigned n) throw()
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((int *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
};
struct GASTextFormatProto : Obj
{
    int pad2[38];
    GASTextFormatProto(int *, int, int) throw();
    static void *operator new(unsigned n) throw()
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((int *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
};
struct Unknown980BD0
{
    void FUN_00980BD0(int, unsigned char);
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned) throw();
__forceinline Obj *TempPtr::Fetch(void *c, unsigned key) throw()
{
    return ((Ptr * (__thiscall *)(void *, Ptr *, unsigned)) FUN_00939640)(c, (Ptr *)this, key)->p;
}
struct Table
{
    void FUN_00928250(void *);
};
struct Value
{
    unsigned char type;
    char a, b, c;
    int data[2];
    void FUN_00983360();
};

struct Handler : GRefCountBaseImpl, GASObjectInterface
{
};
struct Context
{
    char pad[0x90];
    int unk90;
    char pad94[0x1dc];
    Table table;
    char pad274[0x1c];
    Handler *handler;
    TempPtr FUN_00939640(unsigned) throw();
};
struct Storage
{
    struct
    {
        Ctx ctx;
    } init;
};
struct Pair
{
    int *key;
    Ptr *value;
};
struct Locals
{
    Storage storage;
    Pair pair;
    GASValue temp;
};
// Initializes the text format constructor and prototype in the context.
// FUNCTION: 0x009A3FA0
Unknown980BD0 *FUN_009A3FA0(Unknown980BD0 *volatile out, Context *volatile context)
{
    Ptr retained;
    Locals locals;
    Context *c = context;
    locals.storage.init.ctx.p = c;
    locals.storage.init.ctx.kind = 8;
    GASTextFormatCtorFunction *ctor = new GASTextFormatCtorFunction(&locals.storage.init.ctx);
    Unknown980BD0 *saved = out;
    saved->FUN_00980BD0((int)ctor, 0);
    GASTextFormatProto *proto =
        new GASTextFormatProto((int *)&locals.storage.init.ctx, (int)TempPtr().Fetch(c, 1), (int)saved);
    if (proto)
        proto->ops->add(proto);
    retained.p = proto;
    int key = 0x20;
    locals.pair.key = &key;
    locals.pair.value = &retained;
    c->table.FUN_00928250(&locals.pair);
    if (retained.p)
        retained.p->ops->release(retained.p, 0);
    unsigned char *flag = (unsigned char *)&context;
    typedef void(__thiscall * Call)(void *, Value *, void *, void *, unsigned char *);
    Handler *global = c->handler;
    __assume(global);
    GASObjectInterface *h = global;
    *flag = 0;

    Call *slot = (Call *)((char *)*(void **)h + 0x30);
    (*slot)(h, (Value *)&locals.storage.init.ctx, &c->unk90,
            &locals.temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>((int *)out)), flag);
    if (locals.temp.type >= 5)
        ((Value *)&locals.temp)->FUN_00983360();
    if (proto)
        proto->ops->release(proto, 0);

    return out;
}

// From src/ThirdParty_Scaleform/0x009B9A00_FUN_009B9A00.cpp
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
    int pad[6];
    void vfunction16(void *, void *);
    bool FUN_009CB2C0(int **, void *);
};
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
int **__fastcall FUN_0090F280(int **);
struct SoundState
{
    int *unk30;
    __forceinline SoundState()
    {
        FUN_0090F280(&unk30);
    }
};
class GASSoundObject : public GASObject
{
  public:
    SoundState state;
    int unk34;
    GASSoundObject(Input *) throw();
};
// Initializes a sound object from its input's associated state.
// FUNCTION: 0x009B9A00
GASSoundObject::GASSoundObject(Input *input) throw() : GASObject(0)
{
    unk34 = 0;
    Source **source = &input->unk78;
    (*source)->FUN_00939640((Ref **)&input, 8);
    ((GASObject *)((char *)this + 16))->GASObject::vfunction16(source, input);
    Ref *ref = (Ref *)input;
    if (ref)
        ref->unk8->unk4(ref, 0);
}

// From src/ThirdParty_Scaleform/0x009C0840_FUN_009C0840.cpp
class GASMouse : public GASObject
{
  public:
    GASMouse(int **c, int &a) throw() : GASObject(0)
    {
        ((GASObject *)((char *)this + 0x10))->GASObject::vfunction16(c, (void *)a);
    }
};
struct State
{
    void *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};
union Arg {
    GASValue *value;
    unsigned char type;
};

template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State unk30;
    State unk3C;
    int unk48;
    GASPrototype(int **, int, int *) throw();
    virtual ~GASPrototype() throw();
};
struct ProtoInterfaces
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Frees the interface table and drops both constructor references; the base
// destructor runs after (out of line at 0x009C0940).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk48;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk3C);
    FUN_00980BF0(&unk30);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
class GASEnvironment;
// Initializes the rectangle prototype and installs its object value.
// FUNCTION: 0x009C0840
template <>
GASPrototype<GASMouse, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASMouse(context, arg)
{
    unk30.FUN_00980BA0(0, 2);
    unk30.FUN_00980C30(1);
    unk3C.FUN_00980BA0(0, 2);
    unk3C.FUN_00980C30(1);
    unk48 = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    FUN_009CB2C0(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk30.object;
    GASObjectInterface *iface = (GASObjectInterface *)((char *)object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)iface, c, name, &temp.GASValue::GASValue(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x009CAF70_FUN_009CAF70.cpp
class GASIme : public GASObject
{
  public:
    GASIme(int **c, int &a) throw() : GASObject(0)
    {
        ((GASObject *)((char *)this + 0x10))->GASObject::vfunction16(c, (void *)a);
    }
};
struct RefThingCtor
{
    GASValue *FUN_00982B90(GASObject *);
};

template <> GASPrototype<GASIme, GASEnvironment>::~GASPrototype() throw();

typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
// Initializes the IME prototype and installs its object value.
// FUNCTION: 0x009CAF70
template <>
GASPrototype<GASIme, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw() : GASIme(context, arg)
{
    unk30.FUN_00980BA0(0, 2);
    unk30.FUN_00980C30(1);
    unk3C.FUN_00980BA0(0, 2);
    unk3C.FUN_00980C30(1);
    unk48 = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    FUN_009CB2C0(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk30.object;
    GASObjectInterface *iface = (GASObjectInterface *)((char *)object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)iface, c, name, ((RefThingCtor *)&temp)->FUN_00982B90(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
