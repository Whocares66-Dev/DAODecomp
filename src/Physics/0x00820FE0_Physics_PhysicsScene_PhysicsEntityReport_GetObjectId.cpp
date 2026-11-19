// Candidate for 0x00820FE0 Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::GetObjectId

struct ActorRef;

namespace Physics {
unsigned int __cdecl GetActorObjectId(ActorRef* p);

namespace PhysicsScene {

struct SweepHitSource {
    virtual void vf0();
    virtual ActorRef* GetActor();
};

template <class T>
class PhysicsEntityReport {
public:
    unsigned int GetObjectId(unsigned int h0, unsigned int h1, unsigned int h2, unsigned int h3,
                             unsigned int h4, unsigned int h5, unsigned int h6, unsigned int h7,
                             unsigned int h8, unsigned int h9, unsigned int h10, unsigned int h11);
};

}
}

// FUNCTION: 0x00820FE0
unsigned int Physics::PhysicsScene::PhysicsEntityReport<int>::GetObjectId(
    unsigned int h0, unsigned int h1, unsigned int h2, unsigned int h3,
    unsigned int h4, unsigned int h5, unsigned int h6, unsigned int h7,
    unsigned int h8, unsigned int h9, unsigned int h10, unsigned int h11) {
    ActorRef* a = ((Physics::PhysicsScene::SweepHitSource*)h1)->GetActor();
    return Physics::GetActorObjectId(a);
}
