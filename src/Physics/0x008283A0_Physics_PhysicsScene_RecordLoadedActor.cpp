#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

namespace Physics {
class PhysicsScene {
public:
    char pad0[0xE4];
    ECBase::ECDynArray<unsigned int> loadedActors;  // +0xE4
    void RecordLoadedActor(unsigned int actor);
};
}

// FUNCTION: 0x008283A0
namespace Physics {
void PhysicsScene::RecordLoadedActor(unsigned int actor)
{
    if (actor != 0) {
        if (loadedActors.IndexOf(actor) == -1) {
            loadedActors.push_back(actor);
        }
    }
}
}
