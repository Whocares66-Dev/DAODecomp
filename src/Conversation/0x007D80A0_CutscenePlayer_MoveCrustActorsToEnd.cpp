extern "C" void __cdecl _invalid_parameter_noinfo();

#include <vector>
#include "ECBase/ECDynArray.h"
#include "CutscenePlayer.h"




namespace EC {
namespace Cutscene {
class Actor {
public:
    char pad0[0x508];
    int crustTarget;
};
}
}


// FUNCTION: 0x007D80A0
void CutscenePlayer::MoveCrustActorsToEnd()
{
    unsigned int count = actors.size();
    for (unsigned int i = 0; i < count; ++i) {
        EC::Cutscene::Actor* a = actors[i];
        if (a != 0 && a->crustTarget != -1) {
            actors.push_back(actors[i]);
            actors.RemoveAt(i);
            --count;
            --i;
        }
    }
}
