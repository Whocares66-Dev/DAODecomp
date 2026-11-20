namespace OC3Ent { namespace Face {
class FxNamedObject {
public:
    virtual ~FxNamedObject();
    int unk04;
    FxNamedObject();
};
}}
struct FxObjectState {
    int unk[10];
    FxObjectState();
    ~FxObjectState();
};
struct FxArray {
    int a, b, c;
    FxArray() : a(0), b(0), c(0) {}
    ~FxArray();
};
namespace OC3Ent { namespace Face {
class FxActorInstance : public FxNamedObject {
public:
    int unk08;
    bool unk0C, unk0D;
    FxObjectState state;
    FxArray unk38;
    bool unk44;
    FxActorInstance(void* actor);
    void FUN_00A0C5E0(void* actor);
};
}}
// FUNCTION: 0x00A0C6C0
OC3Ent::Face::FxActorInstance::FxActorInstance(void* actor)
    : unk08(0), unk0C(false), unk0D(false), unk44(false)
{
    FUN_00A0C5E0(actor);
}

