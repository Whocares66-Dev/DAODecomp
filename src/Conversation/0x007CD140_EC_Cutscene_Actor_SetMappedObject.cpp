// Candidate for 0x007CD140 EC::Cutscene::Actor::SetMappedObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetMappedObject(unsigned int objectId);

    int pad0[0x1B8 / 4];
    unsigned char pad1;
    bool modelNotOwned;
    short pad2;
    int pad3;
    unsigned int mappedCreatureId;
};
}
}

// FUNCTION: 0x007CD140
void EC::Cutscene::Actor::SetMappedObject(unsigned int objectId)
{
    mappedCreatureId = objectId;
    modelNotOwned = true;
}
