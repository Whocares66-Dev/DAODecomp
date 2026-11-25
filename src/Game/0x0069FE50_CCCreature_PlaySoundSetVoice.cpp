// Candidate for 0x0069FE50 CCCreature::PlaySoundSetVoice. Check: python tools/daocheck.py <this file>
#include "CCCreature.h"
#include "AnimBase.h"
#include "Conversation.h"
#include "EclipseGame.h"

// FUNCTION: 0x0069FE50
void CCCreature::PlaySoundSetVoice(int strId, unsigned char force)
{
    if (!soundSetName.empty())
    {
        ECBase::ECString local_2c(soundSetName);
        ECBase::ECString local_28;
        ECBase::ECString local_0c;
        Conversation::BuildVoiceOverName(strId, soundSetName, &local_28, &local_0c);
        local_2c = local_0c;
        AnimBase* anim = static_cast<SEffectsHolder*>(this)->GetAnimation();
        if (anim != 0)
        {
            if (force != 0 && anim->HasVoice())
            {
                anim->StopVoice(false, true);
            }
            EclipseGame* game = EclipseGame::Get();
            int nonZero = (game->unk254 != 0.0f) ? 1 : 0;
            anim->PlayVoice(local_2c, local_0c, local_28, ((unsigned char)nonZero == 0), true, &soundEmitter.reverbPreset);
        }
    }
}
