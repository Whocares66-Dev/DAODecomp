#include "CCArea.h"
#include "CCTriggerAudioMusicVolume.h"
#include "CClientExoApp.h"

// FUNCTION: 0x0067C2E0
unsigned char CCArea::SetMusicVolumeStateByTag(const ECBase::ECString& tag, int state)
{
    bool result = false;
    unsigned int count = objectIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i) {
        CCTrigger* trig = g_clientExoApp->GetTriggerById(objectIds[i]);
        if (trig != 0 && trig->AsTriggerAudioMusicVolume() != 0 && trig->tagText == tag) {
            trig->AsTriggerAudioMusicVolume()->SetEnterState(state);
            result = true;
        }
    }
    return result;
}
