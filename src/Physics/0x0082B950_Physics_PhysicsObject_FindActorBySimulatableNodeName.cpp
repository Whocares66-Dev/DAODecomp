// Candidate for 0x0082B950 Physics::PhysicsObject::FindActorBySimulatableNodeName.

namespace Physics {

class IPhysicsObject {
public:
};

class PhysicsOwner {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual PhysicsOwner* FindActorBySimulatableNodeName(void* arg);
};

class PhysicsFound {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

class PhysicsObject : public IPhysicsObject {
public:
    int unk4;
    int unk8[(0x28 - 8) / 4];
    PhysicsOwner* owner;
    virtual ~PhysicsObject();
    void* FindActorBySimulatableNodeName(void* arg);
};

}

// FUNCTION: 0x0082B950
void* Physics::PhysicsObject::FindActorBySimulatableNodeName(void* arg)
{
    Physics::PhysicsFound* found = (Physics::PhysicsFound*)owner->FindActorBySimulatableNodeName(arg);
    return found->vf2();
}
