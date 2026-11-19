class ActorRef;

class NxShape {
public:
    virtual void vf00();
    virtual ActorRef* vf04();
};

namespace Physics {
unsigned int __cdecl GetActorObjectId(ActorRef* p);
namespace PhysicsScene {
class PhysicsEntityReport {
public:
    unsigned int GetObjectId(NxShape* shape);
};
}
}

// FUNCTION: 0x00820FC0
unsigned int Physics::PhysicsScene::PhysicsEntityReport::GetObjectId(NxShape* shape)
{
    return Physics::GetActorObjectId(shape->vf04());
}
