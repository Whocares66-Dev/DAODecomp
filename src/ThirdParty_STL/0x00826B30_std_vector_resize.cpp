#include <vector>

namespace Physics {
class ActorUserRecord {
public:
    int objectId;
    int owner;
    int unk8;
    int unkC;
    ActorUserRecord();
    ~ActorUserRecord();
};
}

// FUNCTION: 0x00826B30 std::vector<Physics::ActorUserRecord>::resize
template class std::vector<Physics::ActorUserRecord>;
