namespace Physics {
class IPhysicsTrigger {
public:
    virtual ~IPhysicsTrigger() {}
};
}

namespace Physics {
class PhysicsTrigger : public Physics::IPhysicsTrigger {
public:
    int unk4;
    virtual ~PhysicsTrigger();
};
}

// FUNCTION: 0x00838E00
Physics::PhysicsTrigger::~PhysicsTrigger()
{
    delete (Physics::IPhysicsTrigger*)unk4;
}
