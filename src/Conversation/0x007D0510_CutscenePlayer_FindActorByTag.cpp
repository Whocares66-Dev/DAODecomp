#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace EC {
namespace Cutscene {
class Actor {
public:
    ECBase::ECString tag;
};
}
}

class CutscenePlayer {
public:
    char pad0[0x1c8];
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;

    EC::Cutscene::Actor* FindActorByTag(const ECBase::ECString& tag);
};

// FUNCTION: 0x007D0510
EC::Cutscene::Actor* CutscenePlayer::FindActorByTag(const ECBase::ECString& tag)
{
    for (unsigned int i = 0; i < actors.size(); ++i) {
        EC::Cutscene::Actor* a = actors[i];
        if (a != 0 && a->tag == tag) return actors[i];
    }
    return 0;
}
