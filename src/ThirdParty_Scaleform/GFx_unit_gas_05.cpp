// From src/ThirdParty_Scaleform/0x00929F30_FUN_00929F30.cpp
#include "GRefCountBase.h"
namespace ContextHeader
{
#include "GASGlobalContext.h"
}
using ContextHeader::GASGlobalContext;
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct GASFnCall;
class GASObject;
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

// Preserve the allocation instrumentation used by the object hierarchy.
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

namespace Stub
{
void NoOp(const GASFnCall &);
}
class GASTextFieldCtorFunction : public GASCFunctionObject
{
  public:
    __forceinline GASTextFieldCtorFunction() throw() : GASCFunctionObject(Stub::NoOp)
    {
    }
    virtual ~GASTextFieldCtorFunction()
    {
    }
};

struct GASFunctionRef
{
    GASFunctionObject *function;
    void FUN_00980BD0(GASFunctionObject *, unsigned char);
};

class GASTextFieldProto : public GASObject
{
    int unk18[16];

  public:
    GASTextFieldProto(GASStringContext *, GASObject *, GASFunctionRef *) throw();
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

// Operations absent from the published context and value headers.
struct ContextOperations
{
    void FUN_00928B10(GASStringContext *, GASFunctionObject *);
    GPtr<GASObject> *FUN_00939640(GPtr<GASObject> *, unsigned) throw();
};
struct ValueOperations
{
    GASValue *FUN_00982C80(GASFunctionRef *);
};

__forceinline GASObject *LookupPtr::fetch(GASGlobalContext *global, unsigned key) throw()
{
    return reinterpret_cast<ContextOperations *>(global)->FUN_00939640((GPtr<GASObject> *)this, key)->GetPtr();
}

struct RegistrationLocals
{
    GASStringContext strings;
    PrototypeEntry entry;
    GASValue value;
};

// Registers the TextField prototype and exposes its constructor on the global
// object.
// FUNCTION: 0x00929F30
GASFunctionRef *FUN_00929F30(GASFunctionRef *out, GASGlobalContext *volatile input)
{
    GASObject *held;
    RegistrationLocals locals;
    GASGlobalContext *global = input;
    locals.strings.global = global;
    locals.strings.version = 8;

    GASTextFieldCtorFunction *ctor = new GASTextFieldCtorFunction;
    out->FUN_00980BD0(ctor, 0);
    GASTextFieldProto *proto = new GASTextFieldProto(&locals.strings, LookupPtr().fetch(global, 1), out);

    if (proto)
        proto->AddRef();
    held = proto;
    int key = 10;
    locals.entry.key = &key;
    locals.entry.object = &held;
    reinterpret_cast<PrototypeTable *>(&global->m270)->FUN_00928250(&locals.entry);
    if (held)
        held->Release();

    unsigned char &flags = *(unsigned char *)&input;
    GASObject *receiver = reinterpret_cast<GASObject *>(global->o290);
    __assume(receiver);
    GASObjectInterface *object = receiver;
    typedef void(__thiscall * Method)(GASObjectInterface *, GASStringContext *, GASString *, GASValue *,
                                      unsigned char *);
    flags = 0;
    Method *slot = *(Method **)object + 12;
    (*slot)(object, &locals.strings, reinterpret_cast<GASString *>(reinterpret_cast<char *>(global) + 0x38),
            reinterpret_cast<ValueOperations *>(&locals.value)->FUN_00982C80(out), &flags);
    GASFunctionObject *function;
    if (locals.value.type >= 5)
    {
        locals.value.FUN_00983360();
        function = out->function;
    }
    else
    {
        function = out->function;
    }
    reinterpret_cast<ContextOperations *>(global)->FUN_00928B10(&locals.strings, function);
    if (proto)
        proto->Release();
    return out;
}
