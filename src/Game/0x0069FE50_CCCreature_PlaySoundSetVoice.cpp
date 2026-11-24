// Candidate for 0x0069FE50 CCCreature::PlaySoundSetVoice. Check: python tools/daocheck.py <this file>
#include "ECBase/ECString.h"

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)

class SoundEmitter;

class AnimBase {
public:
    bool HasVoice();
    bool StopVoice(bool deleteEmitter, bool cancelFade);
    bool PlayVoice(void* faceAnim, void* faceGroup, void* eventName, bool faceSync, bool keepPrevious, void* reverbPreset);
};

class EclipseGame {
public:
    int pad0[0x254 / 4];
    float f254;
    static EclipseGame* Get();
};

namespace Conversation {
    void BuildVoiceOverName(int lineStrref, void* bankName, void* outEventPath, void* outLineName);
}

class CCCreature {
public:
    int pad0[0x70 / 4];
    int effects[sizeof(SEffectsHolder) / sizeof(int)]; // SEffectsHolder subobject at 0x070
    int pad1[(0x870 - 0x70 - sizeof(SEffectsHolder)) / 4];
    int soundEmitter[0x60 / 4];          // 0x870
    int pad2[(0x96c - 0x8d0) / 4];
    ECBase::ECString soundSetName;           // 0x96c
    void PlaySoundSetVoice(int strId, unsigned char force);
};

// FUNCTION: 0x0069FE50
void CCCreature::PlaySoundSetVoice(int strId, unsigned char force)
{
    if (!soundSetName.empty())
    {
        ECBase::ECString local_2c(soundSetName);
        ECBase::ECString local_28;
        ECBase::ECString local_0c;
        Conversation::BuildVoiceOverName(strId, &soundSetName, &local_28, &local_0c);
        local_2c = local_0c;
        AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(effects)->GetAnimation());
        if (anim != 0)
        {
            if (force != 0 && anim->HasVoice())
            {
                anim->StopVoice(false, true);
            }
            EclipseGame* game = EclipseGame::Get();
            int nonZero = (game->f254 != 0.0f) ? 1 : 0;
            anim->PlayVoice(&local_2c, &local_0c, &local_28, ((unsigned char)nonZero == 0), true, soundEmitter);
        }
    }
}
