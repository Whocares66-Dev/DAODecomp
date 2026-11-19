namespace GraphicsStructures {
class Object {
public:
    void ReleaseNodePhysicsActor(void* actor);
};

class ObjectNode {
public:
    int pad0[0x154 / 4];
    Object* owner;        // +0x154
    int pad1;
    void* physicsActor;   // +0x15C
    void SetPhysicsActor(void* actor);
};
}

// FUNCTION: 0x0055DBA0
void GraphicsStructures::ObjectNode::SetPhysicsActor(void* actor)
{
    if (physicsActor != 0) {
        owner->ReleaseNodePhysicsActor(physicsActor);
        physicsActor = actor;
        return;
    }
    physicsActor = actor;
}
