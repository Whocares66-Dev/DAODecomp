class CCObject {
public:
    void DispatchAnimationEvents(bool soundOnly);
};

class CutscenePlayer {
public:
    char pad0[0x11b];
    bool animSoundEvents;
};

extern void* g_clientExoApp;

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetMappedCreature();
    void DispatchMappedCreatureAnimationSounds();

    int pad0[0x150 / 4];
    CutscenePlayer* player;
    char pad1[0x1c0 - 0x154];
    unsigned int mappedCreatureId;
};
}
}

// FUNCTION: 0x007CE560
void EC::Cutscene::Actor::DispatchMappedCreatureAnimationSounds()
{
    if (mappedCreatureId != 0xffffffff && player->animSoundEvents && g_clientExoApp != 0) {
        CCObject* obj = (CCObject*)GetMappedCreature();
        if (obj != 0) {
            obj->DispatchAnimationEvents(true);
        }
    }
}
