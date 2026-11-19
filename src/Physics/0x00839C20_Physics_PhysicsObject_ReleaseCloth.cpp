namespace Core {
class VectorStub {
public:
    template<class T> void VectorRemoveValue(T& value);
};
}

namespace Physics {

class PhysicsActor {
public:
    virtual void* ScalarDeletingDestructor(unsigned char flags);
};

class PhysicsObject {
public:
    char pad0[0x18];
    Core::VectorStub list;
    void ReleaseCloth(void* actor);
};

}

// FUNCTION: 0x00839C20
void Physics::PhysicsObject::ReleaseCloth(void* actor)
{
    void* p = actor;
    list.VectorRemoveValue(p);
    if (actor != 0)
        ((PhysicsActor*)actor)->ScalarDeletingDestructor(1);
}
