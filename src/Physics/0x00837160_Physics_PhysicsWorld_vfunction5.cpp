namespace Physics {
class IPhysicsObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* a);
};

class PhysicsWorld {
public:
    virtual void vfunction5(void* a, void* obj);
};
}

// FUNCTION: 0x00837160
void Physics::PhysicsWorld::vfunction5(void* a, void* obj)
{
    ((IPhysicsObject*)obj)->Slot4(a);
}
