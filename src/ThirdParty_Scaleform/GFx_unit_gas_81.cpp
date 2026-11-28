#include "GASGlobalContext.h"
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009C49B0_FUN_009C49B0.cpp
// Keep the context header's embedded base separate from the complete base
// declaration.

struct GASFnCall;
class GASObject;
class GASGlobalContext;
class GASValue;
struct GASString;

struct GASStringContext
{
    GASGlobalContext *global;
    unsigned char version;
};

class GRefCountBaseImpl;
struct RefCountOps
{
    void(__thiscall *add)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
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
    static __forceinline void *operator new(unsigned size) throw()
    {
        void *p = GMemory::Alloc(size);
        if (p)
        {
            unsigned *words = static_cast<unsigned *>(p);
            words[1] = 0x56471e89;
            words[2] = 0x9fe1234a;
        }
        return p;
    }
};
class GASFunctionObject : public GASObject
{
    int unk18[6];
};

typedef void (*NativeFunction)(const GASFnCall &);
class GASCFunctionObject : public GASFunctionObject
{
  public:
    GASCFunctionObject(NativeFunction) throw();
    NativeFunction unk30;
};

void FUN_009C4360(const GASFnCall &);
class GASTransformCtorFunction : public GASCFunctionObject
{
  public:
    __forceinline GASTransformCtorFunction() throw() : GASCFunctionObject(FUN_009C4360)
    {
    }
    virtual ~GASTransformCtorFunction()
    {
    }
};

struct GASFunctionRef
{
    void FUN_00980BD0(GASFunctionObject *, unsigned char);
};

class GASTransformProto : public GASObject
{
    int unk18[19];

  public:
    GASTransformProto(GASStringContext *, GASObject *, GASFunctionRef *) throw();
};

struct PrototypeEntry
{
    int *key;
    GASObject **object;
};

struct PrototypeTable
{
    void FUN_00928250(PrototypeEntry *);
};

struct GASString
{
    struct GASStringNode *node;
};

struct LookupPtr
{
    GASObject *object;
    LookupPtr() throw()
    {
    }
    __forceinline GASObject *fetch(GASGlobalContext *, unsigned) throw();
    ~LookupPtr() throw()
    {
        if (object)
            object->Release();
    }
};

GPtr<GASObject> *__fastcall FUN_00939640(GASGlobalContext *, void *, GPtr<GASObject> *, unsigned) throw();
GASValue *__fastcall FUN_00982C80(GASValue *, void *, GASFunctionRef *);

__forceinline GASObject *LookupPtr::fetch(GASGlobalContext *global, unsigned key) throw()
{
    return ((GPtr<GASObject> * (__thiscall *)(GASGlobalContext *, GPtr<GASObject> *, unsigned))
                FUN_00939640)(global, (GPtr<GASObject> *)this, key)
        ->GetPtr();
}

// The package dispatch slot has a registration signature absent from the public
// objectInterface.
struct RegistrationOps
{
    void *slots[12];
    void(__thiscall *publish)(GASObjectInterface *, GASStringContext *, GASString *, GASValue *, unsigned char *);
};

struct RegistrationLocals
{
    GASStringContext strings;
    PrototypeEntry entry;
    GASValue value;
};

// Registers the Transform prototype and exposes its constructor on the global
// object.
// FUNCTION: 0x009C49B0
GASFunctionRef *FUN_009A8930(GASFunctionRef *out, GASGlobalContext *volatile input)
{
    GASObject *held;
    RegistrationLocals locals;
    GASGlobalContext *global = input;
    locals.strings.global = global;
    locals.strings.version = 8;

    GASTransformCtorFunction *ctor = new GASTransformCtorFunction;
    out->FUN_00980BD0(ctor, 0);
    GASTransformProto *proto = new GASTransformProto(&locals.strings, LookupPtr().fetch(global, 1), out);

    if (proto)
        proto->AddRef();
    held = proto;
    int key = 12;
    locals.entry.key = &key;
    locals.entry.object = &held;
    reinterpret_cast<PrototypeTable *>(&global->m270)->FUN_00928250(&locals.entry);
    if (held)
        held->Release();

    unsigned char flags = 0;
    (*reinterpret_cast<RegistrationOps **>(
         reinterpret_cast<char *>(*reinterpret_cast<GASObject **>(reinterpret_cast<char *>(global) + 0x280)) + 0x10))
        ->publish(reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(*reinterpret_cast<GASObject **>(
                                                             reinterpret_cast<char *>(global) + 0x280)) +
                                                         0x10),
                  &locals.strings, reinterpret_cast<GASString *>(reinterpret_cast<char *>(global) + 0x40),
                  ((GASValue * (__thiscall *)(GASValue *, GASFunctionRef *)) FUN_00982C80)(&locals.value, out), &flags);
    if (locals.value.type >= 5)
        locals.value.FUN_00983360();
    if (proto)
        proto->Release();
    return out;
}
