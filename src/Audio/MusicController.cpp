#include "MusicController.h"
#include "MusicThemeWrapper.h"
#include "SoundManager.h"

// From src/Audio/0x005B6CD0_MusicController_SetIntensity.cpp
// FUNCTION: 0x005B6CD0
bool MusicController::SetIntensity(float state, float delay)
{
    this->pendingStateDelay = delay;
    this->pendingState = state;
    return false;
}

// From src/Audio/0x005B7080_MusicController_StopTheme.cpp
// FUNCTION: 0x005B7080
void MusicController::StopTheme(int arg)
{
    if (this->initialised && this->theme) {
        this->theme->Stop(arg);
    }
}

// From src/Audio/0x005B70A0_MusicController_IsThemePlaying.cpp
// FUNCTION: 0x005B70A0
bool MusicController::IsThemePlaying()
{
    if (this->initialised && this->theme != 0) {
        return this->theme->IsPlaying(true);
    }
    return false;
}

// From src/Audio/0x005B7130_MusicController_SetVolume.cpp
// FUNCTION: 0x005B7130
void MusicController::SetVolume(float volume)
{
    this->volume = volume;
    if (this->theme != 0) {
        this->theme->SetVolume(volume * this->optionsVolume);
    }
}

// From src/Audio/0x005BB510_MusicController_SetTheme.cpp
// FUNCTION: 0x005BB510
bool MusicController::SetTheme(ECBase::ECString& name, bool oneShot)
{
    if (!initialised || musicDisabled || name.size() == 0) {
        StopTheme(0);
        return false;
    }
    if (theme == 0) {
        theme = new MusicThemeWrapper();
    } else if (name == themeName) {
        return true;
    }
    if (theme->SetTheme(name, 5)) {
        SetVolume(volume);
        themeName = name;
        oneShotTheme = oneShot;
        if (!oneShot) {
            returnTheme = name;
        }
    }
    lastMode = -1;
    return true;
}

// From src/Audio/0x005BCCD0_MusicController_UpdateDucks.cpp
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
