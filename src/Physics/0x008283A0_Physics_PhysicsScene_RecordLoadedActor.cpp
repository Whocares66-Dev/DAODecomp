namespace std {
template <class T>
struct vector {
    int VectorIndexOf(T* value);
    void push_back(const T& value);
};
}

namespace Physics {
class PhysicsScene {
public:
    char pad0[0xE4];
    std::vector<unsigned int> loadedActors;  // +0xE4
    void RecordLoadedActor(unsigned int actor);
};
}

// FUNCTION: 0x008283A0
namespace Physics {
void PhysicsScene::RecordLoadedActor(unsigned int actor)
{
    if (actor != 0) {
        if (loadedActors.VectorIndexOf(&actor) == -1) {
            loadedActors.push_back(actor);
        }
    }
}
}
