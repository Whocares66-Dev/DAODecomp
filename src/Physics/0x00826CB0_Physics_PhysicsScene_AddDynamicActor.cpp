// Candidate for 0x00826CB0 Physics::PhysicsScene::AddDynamicActor.

namespace std {
template<class K>
struct set {
    void Insert(const unsigned int* value);
};
}

namespace Physics {
class PhysicsScene {
public:
    void AddDynamicActor(void* actor);
    char pad0[0xd4];
    std::set<unsigned int> unkD4;   // +0xd4
};
}

// FUNCTION: 0x00826CB0
namespace Physics {
void PhysicsScene::AddDynamicActor(void* actor)
{
    unkD4.Insert((const unsigned int*)&actor);
}
}
