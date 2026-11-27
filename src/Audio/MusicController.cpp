#include "MusicController.h"
#include "MusicThemeWrapper.h"
#include "SoundManager.h"
#include "ECBase/ECString.h"
#include <string>

class MusicThemeWrapper;

// FUNCTION: 0x005B6CB0
bool MusicController::Initialize(bool musicDisabled)
{
    this->musicDisabled = musicDisabled;
    this->initialised = true;
    return true;
}

// FUNCTION: 0x005B6CD0
bool MusicController::SetIntensity(float state, float delay)
{
    this->pendingStateDelay = delay;
    this->pendingState = state;
    return false;
}

// FUNCTION: 0x005B7070
void MusicController::RestartTheme()
{
    if (this->theme != 0)
    {
        this->theme->Restart();
    }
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

// FUNCTION: 0x005B7110
bool MusicController::SetTrack(void* track, bool flag, bool force)
{
    if (this->theme != 0)
    {
        return this->theme->SetTrack((ECBase::ECString *)(track), flag, force);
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

// FUNCTION: 0x005B7470
void MusicController::ResetTheme()
{
    MusicThemeWrapper* t = this->theme;
    if (t != 0) {
        t->~MusicThemeWrapper();
        ::operator delete(t);
        this->theme = 0;
    }
    this->pendingStateDelay = -1.0f;
    this->pendingState = 0.0f;
    this->themeName.Assign(L"");
    this->returnTheme.Assign(L"");
    this->lastMode = -1;
    this->oneShotTheme = 0;
}

// FUNCTION: 0x005B7850
MusicController::~MusicController()
{
    ResetTheme();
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

// From src/Audio/0x005BB630_MusicController_Update.cpp
// FUNCTION: 0x005BB630
void MusicController::Update(float dt)
{
    int mode = SoundManager::Get()->gameMode;
    if (!theme)
        return;

    if (mode != 9 && pendingStateDelay >= 0.0f) {
        pendingStateDelay -= dt;
        if (pendingStateDelay <= 0.0f) {
            pendingStateDelay = -1.0f;
            theme->SetMusicState(pendingState);
        }
    }

    if (lastMode != mode) {
        if (lastMode == 9)
            RestartTheme();
        pendingTrackDelay = -1.0f;
        if (mode == 1) {
            static ECBase::ECString s_combatTrack(L"combat");
            if (lastMode == 5 || lastMode == 4 || lastMode == 3) {
                pendingTrackDelay = 6.0f;
                pendingTrack = s_combatTrack;
                pendingReturnToMain = false;
            } else {
                theme->SetTrack(&s_combatTrack, false, false);
            }
        } else if (mode == 5) {
            if (lastMode != 4) {
                static ECBase::ECString s_mainTrack5(L"main");
                theme->SetTrack(&s_mainTrack5, false, false);
            }
        } else if (mode == 4) {
            if (lastMode != 5) {
                static ECBase::ECString s_mainTrack4(L"main");
                theme->SetTrack(&s_mainTrack4, false, false);
            }
        } else if (mode == 0 || mode == 8) {
            static ECBase::ECString s_mainTrack0(L"main");
            theme->SetTrack(&s_mainTrack0, false, false);
        } else if (mode == 2) {
            static ECBase::ECString s_deathTrack(L"death");
            theme->SetTrack(&s_deathTrack, false, false);
        } else if (mode == 11) {
            static ECBase::ECString s_chargenTrack(L"chargen");
            theme->SetTrack(&s_chargenTrack, false, false);
        }
        lastMode = mode;
    } else if (pendingTrackDelay >= 0.0f) {
        pendingTrackDelay -= dt;
        if (pendingTrackDelay <= 0.0f) {
            pendingTrackDelay = -1.0f;
            if (pendingTrack.size() != 0) {
                theme->SetTrack(&pendingTrack, pendingReturnToMain, false);
                pendingTrack.Assign(L"");
            }
        }
    }

    if (oneShotTheme && theme->HasTrackEnded()) {
        SetTheme(returnTheme, false);
        oneShotTheme = 0;
    }

    theme->Update(dt, mode == 5 || mode == 4);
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
