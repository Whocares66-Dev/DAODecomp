class FxActorInstanceOwner;
namespace OC3Ent { namespace Face {
void FxFree(void* p, int size);
class FxName {
    int unk0;
public:
    ~FxName();
};
class FxObject {
public:
    virtual ~FxObject();
};
class FxNamedObject : public FxObject {
public:
    FxName name;
    ::FxActorInstanceOwner* owner;
    virtual ~FxNamedObject();
};
}}

class FxNameOwner : public OC3Ent::Face::FxName {
public:
    OC3Ent::Face::FxName member;
    ~FxNameOwner();
};

struct ActorBuf {
    void* data;
    int count;
    int cap;
    ~ActorBuf() {
        OC3Ent::Face::FxFree(data, count * 0x30);
        data = 0;
        cap = 0;
        count = 0;
    }
};

class FxActorInstanceOwner {
public:
    void FUN_00A0AC30(void* inst);
};

namespace OC3Ent { namespace Face {
class FxActorInstance : public FxNamedObject {
public:
    int unkC;
    FxNameOwner names;
    char pad[0x38 - 0x18];
    ActorBuf buf;
    virtual ~FxActorInstance();
};
}}

// Destroys an actor instance: detaches from its owner, frees the buffer.
// FUNCTION: 0x00A0BFC0
OC3Ent::Face::FxActorInstance::~FxActorInstance()
{
    if (owner)
        owner->FUN_00A0AC30(this);
}
