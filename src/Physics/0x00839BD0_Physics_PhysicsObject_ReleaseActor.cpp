// Candidate for 0x00839BD0 Physics::PhysicsObject::ReleaseActor.

namespace Physics {

class PhysicsScene {
public:
    void QueueObjectRelease(void* object);
};

class PhysicsObject {
public:
    int unk0;
    PhysicsScene* scene;            // +4
    int unk8;                       // +8: vector storage (stand-in)
    void ReleaseActor(void* actor);
};

}

namespace Core {
class Vector {
public:
    template <class T> void VectorRemoveValue(T& value);
};
}

// FUNCTION: 0x00839BD0
void Physics::PhysicsObject::ReleaseActor(void* actor)
{
    void* v = actor;
    reinterpret_cast<Core::Vector*>(&unk8)->VectorRemoveValue<void*>(v);
    scene->QueueObjectRelease(actor);
}
