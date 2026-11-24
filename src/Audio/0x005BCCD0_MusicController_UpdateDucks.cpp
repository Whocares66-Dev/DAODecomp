#include "MusicController.h"
#include "MusicThemeWrapper.h"
#include "SoundManager.h"

// FUNCTION: 0x005BCCD0
void MusicController::UpdateDucks()
{
    bool playing = IsThemePlaying();
    ECBase::ECString track;
    if (theme != 0)
        theme->GetCurrentTrackName(&track);
    if (themePlayingSeen == playing) {
        if (!(seenTrack != &track))
            goto store;
    }
    if (track == L"main") {
        if (playing) {
            if (optionsVolume > 0.0f) {
                { ECBase::ECString name(L"audio_categories/ducking/OnExploreMusic"); SoundManager::Get()->PlayOneShot(&name, 0, false, 0); }
                { ECBase::ECString name(L"audio_categories/ducking/OnCombatMusic"); SoundManager::Get()->StopByPath(&name); }
            }
            goto checkplaying;
        }
        goto both;
    }
    if (track == L"combat") {
        if (!playing)
            goto both;
        if (!(optionsVolume > 0.0f))
            goto checkplaying;
        { ECBase::ECString name(L"audio_categories/ducking/OnCombatMusic"); SoundManager::Get()->PlayOneShot(&name, 0, false, 0); }
        { const ECBase::ECString& name = ECBase::ECString(L"audio_categories/ducking/OnExploreMusic"); SoundManager::Get()->StopByPath(const_cast<ECBase::ECString*>(&name)); }
        goto checkplaying;
    }
    { const ECBase::ECString& name = ECBase::ECString(L"audio_categories/ducking/OnCombatMusic"); SoundManager::Get()->StopByPath(const_cast<ECBase::ECString*>(&name)); }
    { ECBase::ECString name(L"audio_categories/ducking/OnExploreMusic"); SoundManager::Get()->StopByPath(&name); }
checkplaying:
    if (playing)
        goto store;
both:
    { const ECBase::ECString& name = ECBase::ECString(L"audio_categories/ducking/OnCombatMusic"); SoundManager::Get()->StopByPath(const_cast<ECBase::ECString*>(&name)); }
    { const ECBase::ECString& name = ECBase::ECString(L"audio_categories/ducking/OnExploreMusic"); SoundManager::Get()->StopByPath(const_cast<ECBase::ECString*>(&name)); }
store:
    seenTrack = track;
    themePlayingSeen = playing;
}
