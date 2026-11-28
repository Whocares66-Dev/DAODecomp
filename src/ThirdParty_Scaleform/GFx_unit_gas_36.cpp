// From src/ThirdParty_Scaleform/0x009A4B40_FUN_009A4B40.cpp
#include "GASEnvironment.h" // verified class header (tools/adopt.py)
#include <new>
// This header carries a minimal environment view; keep it separate from the
// full environment.
namespace ObjectInterfaceHeader
{
#include "GASObjectInterface.h"
}
using ObjectInterfaceHeader::GASObjectInterface;
using ObjectInterfaceHeader::GASValue;
class GASObject;

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    int pad[6];
    virtual bool SetMember(ObjectInterfaceHeader::GASEnvironment *, const GASValue &, const GASValue &,
                           const ObjectInterfaceHeader::GASPropFlags &);
    virtual bool SetMember(ObjectInterfaceHeader::GASEnvironment *, const ObjectInterfaceHeader::GASString &,
                           const GASValue &, const ObjectInterfaceHeader::GASPropFlags &);
    virtual bool GetMember(ObjectInterfaceHeader::GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(ObjectInterfaceHeader::GASEnvironment *, const ObjectInterfaceHeader::GASString &,
                           GASValue *);
    virtual bool FindMember(ObjectInterfaceHeader::GASStringContext *, const ObjectInterfaceHeader::GASString &,
                            ObjectInterfaceHeader::GASMember *);
    virtual bool DeleteMember(ObjectInterfaceHeader::GASStringContext *, const ObjectInterfaceHeader::GASString &);
    virtual bool SetMemberFlags(ObjectInterfaceHeader::GASStringContext *, const ObjectInterfaceHeader::GASString &,
                                unsigned char);
    virtual void VisitMembers(ObjectInterfaceHeader::GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(ObjectInterfaceHeader::GASStringContext *, const ObjectInterfaceHeader::GASString &, bool);
    virtual bool SetMemberRaw(ObjectInterfaceHeader::GASStringContext *, const ObjectInterfaceHeader::GASString &,
                              const GASValue &, const ObjectInterfaceHeader::GASPropFlags &);
    virtual bool GetMemberRaw(ObjectInterfaceHeader::GASStringContext *, const ObjectInterfaceHeader::GASString &,
                              GASValue *);
    virtual void vf15();
    GASObject(int) throw();
    void vfunction16(GASEnvironment *, GASObject *);
};

struct BroadcasterListeners
{
    GASObject **items;
    unsigned size, capacity;
    __forceinline BroadcasterListeners() : items(0), size(0), capacity(0)
    {
    }
};

class GASAsBroadcaster : public GASObject
{
  public:
    BroadcasterListeners listeners;

    __forceinline void init(GASEnvironment *env, GASObject *obj)
    {
        reinterpret_cast<GASObject *>(static_cast<GASObjectInterface *>(this))->GASObject::vfunction16(env, obj);
    }

    __forceinline GASAsBroadcaster(GASEnvironment *&env, GASObject *&obj) throw() : GASObject(0)
    {
        init(env, obj);
    }
};

// Additional value operations used by this prototype, with storage supplied by
// the header.
struct GASValueOperations : GASValue
{
    void *FUN_00982C80(int *);
    GASValue *FUN_00982B90(GASObject *);
};

union Arg {
    GASValue *value;
    unsigned char type;
};

struct PrototypeState
{
    GASObject *object;
    int unk4, unk8;
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);

    __forceinline PrototypeState() throw()
    {
        FUN_00980BA0(0, 2);
        FUN_00980C30(1);
    }
};

template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool GetMemberRaw(ObjectInterfaceHeader::GASStringContext *, const ObjectInterfaceHeader::GASString &,
                              GASValue *);
    PrototypeState unk3C, unk48;
    int unk54;
    virtual void vf18();
    virtual void vf19();

    GASPrototype(GASEnvironment *, GASObject *, int *) throw();
    bool FUN_009200A0(GASEnvironment *, Arg);
};

// Initializes the broadcaster prototype and registers it on the object in its
// first state.
// FUNCTION: 0x009A4B40
template <>
GASPrototype<GASAsBroadcaster, GASEnvironment>::GASPrototype(GASEnvironment *env, GASObject *obj, int *source) throw()
    : GASAsBroadcaster(env, obj)
{
    unk54 = 0;
    GASValueOperations value;
    value.FUN_00982C80(source);
    Arg arg;
    arg.value = &value;
    FUN_009200A0(env, arg);
    if (value.type >= 5)
        value.FUN_00983360();

    GASObject *object = unk3C.object;
    __assume(object != 0);
    GASObjectInterface *receiver = static_cast<GASObjectInterface *>(object);
    void *name = reinterpret_cast<char *>(*reinterpret_cast<void **>(env)) + 0x11c;
    *reinterpret_cast<unsigned char *>(&obj) = 3;

    typedef void(__thiscall * Operation)(GASObjectInterface *, GASEnvironment *, void *, GASValue *, unsigned char *);
    Operation &operation = (*reinterpret_cast<Operation **>(receiver))[12];
    operation((GASObjectInterface *volatile &)receiver, env, name, value.FUN_00982B90(this),
              reinterpret_cast<unsigned char *>(&obj));
    if (value.type >= 5)
        value.FUN_00983360();
}
