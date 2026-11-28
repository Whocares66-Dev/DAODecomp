// From src/ThirdParty_Scaleform/0x009A8930_FUN_009A8930.cpp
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

struct RefCountOps
{
    void(__thiscall *add)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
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
    int unk14[6];
};

typedef void (*NativeFunction)(const GASFnCall &);
class GASCFunctionObject : public GASFunctionObject
{
  public:
    GASCFunctionObject(NativeFunction) throw();
    NativeFunction unk30;
};

void FUN_009A8030(const GASFnCall &);
class GASRectangleCtorFunction : public GASCFunctionObject
{
  public:
    __forceinline GASRectangleCtorFunction() throw() : GASCFunctionObject(FUN_009A8030)
    {
    }
    virtual ~GASRectangleCtorFunction()
    {
    }
};

struct GASFunctionRef
{
    void FUN_00980BD0(GASFunctionObject *, unsigned char);
};

class GASRectangleProto : public GASObject
{
    int unk14[13];

  public:
    GASRectangleProto(GASStringContext *, GASObject *, GASFunctionRef *) throw();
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

struct RegistrationObjectCalls
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void vf30(GASStringContext *, GASString *, GASValue *, unsigned char *);
};
struct RegistrationContextView
{
  public:
    char pad0[0x4c];
    GASString unk4C;
    char pad50[0x220];
    PrototypeTable prototypes;
    char pad271[0xf];
    GASObject *unk280;

    GPtr<GASObject> *FUN_00939640(GPtr<GASObject> *, unsigned) throw();
};

__forceinline GASObject *LookupPtr::fetch(GASGlobalContext *global, unsigned key) throw()
{
    return reinterpret_cast<RegistrationContextView *>(global)->FUN_00939640((GPtr<GASObject> *)this, key)->GetPtr();
}

struct RegistrationValueOps
{
    GASValue *FUN_00982C80(GASFunctionRef *);
};

struct RegistrationLocals
{
    GASStringContext strings;
    PrototypeEntry entry;
    GASValue value;
};

// Registers the Rectangle prototype and exposes its constructor on the global
// object.
// FUNCTION: 0x009A8930
GASFunctionRef *FUN_009A8930(GASFunctionRef *out, GASGlobalContext *volatile input)
{
    GASObject *held;
    RegistrationLocals locals;
    GASGlobalContext *global = input;
    locals.strings.global = global;
    locals.strings.version = 8;

    GASRectangleCtorFunction *ctor = new GASRectangleCtorFunction;
    out->FUN_00980BD0(ctor, 0);
    GASRectangleProto *proto = new GASRectangleProto(&locals.strings, LookupPtr().fetch(global, 1), out);

    if (proto)
        proto->AddRef();
    held = proto;
    int key = 15;
    locals.entry.key = &key;
    locals.entry.object = &held;
    reinterpret_cast<PrototypeTable *>(&global->m270)->FUN_00928250(&locals.entry);
    if (held)
        held->Release();

    unsigned char flags = 0;
    reinterpret_cast<RegistrationObjectCalls *>(
        reinterpret_cast<char *>(reinterpret_cast<RegistrationContextView *>(global)->unk280) + 0x10)
        ->vf30(&locals.strings, &reinterpret_cast<RegistrationContextView *>(global)->unk4C,
               reinterpret_cast<RegistrationValueOps *>(&locals.value)->FUN_00982C80(out), &flags);
    if (locals.value.type >= 5)
        locals.value.FUN_00983360();
    if (proto)
        proto->Release();
    return out;
}
