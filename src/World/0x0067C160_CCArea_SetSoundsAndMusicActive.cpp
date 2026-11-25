#include "CCArea.h"
#include "CCSoundObject.h"
#include "SoundManager.h"
#include "MusicController.h"
#include "CClientExoApp.h"

// FUNCTION: 0x0067C160
void CCArea::SetSoundsAndMusicActive(bool active)
{
    unsigned int count = objectIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i) {
        CCSoundObject* snd = g_clientExoApp->GetSoundObjectById(objectIds[i]);
        if (snd != 0)
            snd->SetActive((unsigned char)active);
    }
    if (SoundManager::Get()->music != 0) {
        MusicController* mc = SoundManager::Get()->music;
        if (active) {
            mc->SetTheme(musicPreset, false);
            return;
        }
        mc->SetIntensity(0.0f, 0.0f);
    }
}
