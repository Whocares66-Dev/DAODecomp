#include "CutscenePlayer.h"
#include "CCObject.h"
#include "EC/Cutscene/Actor.h"



extern void* g_clientExoApp;

namespace EC {
}

// FUNCTION: 0x007CE560
void EC::Cutscene::Actor::DispatchMappedCreatureAnimationSounds()
{
    if (mappedCreatureId != 0xffffffff && player->unk11B[0] && g_clientExoApp != 0) {
        CCObject* obj = (CCObject*)GetMappedCreature();
        if (obj != 0) {
            obj->DispatchAnimationEvents(true);
        }
    }
}
