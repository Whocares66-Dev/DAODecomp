void __cdecl operator delete(void*);

namespace Physics {
class IPhysicsTrigger {
public:
    virtual ~IPhysicsTrigger();
};
}

namespace Physics {
class PhysicsTrigger : public Physics::IPhysicsTrigger {
public:
    virtual ~PhysicsTrigger();
    PhysicsTrigger* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x00838E90
Physics::PhysicsTrigger* Physics::PhysicsTrigger::ScalarDelete(unsigned char flags)
{
    this->PhysicsTrigger::~PhysicsTrigger();
    if (flags & 1)
        operator delete(this);
    return this;
}
