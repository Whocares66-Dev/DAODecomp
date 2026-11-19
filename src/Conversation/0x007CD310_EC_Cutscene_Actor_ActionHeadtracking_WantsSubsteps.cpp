// Candidate for 0x007CD310 EC::Cutscene::Actor::ActionHeadtracking::WantsSubsteps

namespace EC {
namespace Cutscene {

class CutscenePlayer {
public:
    char pad0[0x118];
    unsigned char field_0x118;
    char pad1[5];
    unsigned char field_0x11e;
};

class ActorState {
public:
    char pad0[0x150];
    CutscenePlayer* player;
};

namespace Actor {
class ActionHeadtracking {
public:
    int WantsSubsteps();
private:
    char pad0[0x10];
    ActorState* actor;
};
}
}
}

// FUNCTION: 0x007CD310
int EC::Cutscene::Actor::ActionHeadtracking::WantsSubsteps()
{
    EC::Cutscene::CutscenePlayer* pCVar1 = actor->player;
    if (pCVar1->field_0x118 != 0) {
        if (pCVar1->field_0x11e == 0) {
            return false;
        }
    }
    return true;
}
