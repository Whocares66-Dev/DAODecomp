#include "MusicController.h"
#include "MusicThemeWrapper.h"
#include "SoundManager.h"
#include "ECBase/ECString.h"
#include "SoundEventInstance.h"

static __forceinline ECBase::ECString *TrackArgument(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

static __forceinline bool SetThemeNamed(MusicController *controller, const ECBase::ECString &name)
{
    return controller->SetTheme(*TrackArgument(name), false);
}

// FUNCTION: 0x005B6BE0
MusicController::MusicController()
{
    lastMode = -1;
    volume = 1.0f;
    initialised = 0;
    optionsVolume = 1.0f;
    musicDisabled = 0;
    theme = 0;
    pendingStateDelay = -1.0f;
    oneShotTheme = 0;
    themePlayingSeen = 0;
    pendingState = 0.0f;
    endOfGameCredits = 0;
    creditsUseChargenTrack = 1;
    pendingTrack.delay = -1.0f;
}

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
    if (this->initialised && this->theme)
    {
        this->theme->Stop(arg);
    }
}

// From src/Audio/0x005B70A0_MusicController_IsThemePlaying.cpp
// FUNCTION: 0x005B70A0
bool MusicController::IsThemePlaying()
{
    if (this->initialised && this->theme != 0)
    {
        return this->theme->IsPlaying(true);
    }
    return false;
}

// FUNCTION: 0x005B70C0
bool MusicController::PlayTrack(void *trackInfo)
{
    SoundEventInstance::MusicTrack *info = static_cast<SoundEventInstance::MusicTrack *>(trackInfo);
    if (this->theme != 0)
    {
        if (info->delay <= 0.0f)
        {
            return this->theme->SetTrack(&info->name, *reinterpret_cast<const bool *>(&info->returnToMain), false);
        }
        this->pendingTrack.name = info->name;
        this->pendingTrack.delay = info->delay;
        this->pendingTrack.returnToMain = *reinterpret_cast<const bool *>(&info->returnToMain);
        return true;
    }
    return false;
}

// FUNCTION: 0x005B7110
bool MusicController::SetTrack(void *track, bool flag, bool force)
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
    if (this->theme != 0)
    {
        this->theme->SetVolume(volume * this->optionsVolume);
    }
}

// FUNCTION: 0x005B73F0
void MusicController::ReturnToMainIfFlagged()
{
    if (this->theme != 0)
    {
        if (this->theme->GetReturnToMainOnEnd())
        {
            this->SetTrack(TrackArgument(L"main"), false, true);
        }
    }
}

// FUNCTION: 0x005B7470
void MusicController::ResetTheme()
{
    MusicThemeWrapper *t = this->theme;
    if (t != 0)
    {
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
bool MusicController::SetTheme(ECBase::ECString &name, bool oneShot)
{
    if (!initialised || musicDisabled || name.size() == 0)
    {
        StopTheme(0);
        return false;
    }
    if (theme == 0)
    {
        theme = new MusicThemeWrapper();
    }
    else if (name == themeName)
    {
        return true;
    }
    if (theme->SetTheme(name, 5))
    {
        SetVolume(volume);
        themeName = name;
        oneShotTheme = oneShot;
        if (!oneShot)
        {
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

    if (mode != 9 && pendingStateDelay >= 0.0f)
    {
        pendingStateDelay -= dt;
        if (pendingStateDelay <= 0.0f)
        {
            pendingStateDelay = -1.0f;
            theme->SetMusicState(pendingState);
        }
    }

    if (lastMode != mode)
    {
        if (lastMode == 9)
            RestartTheme();
        pendingTrack.delay = -1.0f;
        if (mode == 1)
        {
            static ECBase::ECString s_combatTrack(L"combat");
            if (lastMode == 5 || lastMode == 4 || lastMode == 3)
            {
                pendingTrack.delay = 6.0f;
                pendingTrack.name = s_combatTrack;
                pendingTrack.returnToMain = false;
            }
            else
            {
                theme->SetTrack(&s_combatTrack, false, false);
            }
        }
        else if (mode == 5)
        {
            if (lastMode != 4)
            {
                static ECBase::ECString s_mainTrack5(L"main");
                theme->SetTrack(&s_mainTrack5, false, false);
            }
        }
        else if (mode == 4)
        {
            if (lastMode != 5)
            {
                static ECBase::ECString s_mainTrack4(L"main");
                theme->SetTrack(&s_mainTrack4, false, false);
            }
        }
        else if (mode == 0 || mode == 8)
        {
            static ECBase::ECString s_mainTrack0(L"main");
            theme->SetTrack(&s_mainTrack0, false, false);
        }
        else if (mode == 2)
        {
            static ECBase::ECString s_deathTrack(L"death");
            theme->SetTrack(&s_deathTrack, false, false);
        }
        else if (mode == 11)
        {
            static ECBase::ECString s_chargenTrack(L"chargen");
            theme->SetTrack(&s_chargenTrack, false, false);
        }
        lastMode = mode;
    }
    else if (pendingTrack.delay >= 0.0f)
    {
        pendingTrack.delay -= dt;
        if (pendingTrack.delay <= 0.0f)
        {
            pendingTrack.delay = -1.0f;
            if (pendingTrack.name.size() != 0)
            {
                theme->SetTrack(&pendingTrack.name, pendingTrack.returnToMain, false);
                pendingTrack.name.Assign(L"");
            }
        }
    }

    if (oneShotTheme && theme->HasTrackEnded())
    {
        SetTheme(returnTheme, false);
        oneShotTheme = 0;
    }

    theme->Update(dt, mode == 5 || mode == 4);
}

// FUNCTION: 0x005BBA20
void MusicController::StartCreditsMusic()
{
    if (endOfGameCredits != 0)
    {
        SetThemeNamed(this, L"music/_EndOfGameCredits");
    }
    else
    {
        if (theme == 0)
            return;
        if (creditsUseChargenTrack != 0)
        {
            theme->SetTrack(TrackArgument(L"chargen"), false, false);
        }
        else
        {
            theme->SetTrack(TrackArgument(L"credits_df"), false, false);
        }
    }
}

// FUNCTION: 0x005BBB00
void MusicController::EndCreditsMusic()
{
    if (endOfGameCredits != 0)
    {
        {
            SetThemeNamed(this, L"music/_menu");
        }
        endOfGameCredits = 0;
    }
    else if (theme != 0)
    {
        theme->SetTrack(TrackArgument(L"main"), false, false);
    }
}

// From src/Audio/0x005BCCD0_MusicController_UpdateDucks.cpp
// FUNCTION: 0x005BCCD0
void MusicController::UpdateDucks()
{
    bool playing = IsThemePlaying();
    ECBase::ECString track;
    if (theme != 0)
        theme->GetCurrentTrackName(&track);
    if (themePlayingSeen == playing)
    {
        if (!(seenTrack != &track))
            goto store;
    }
    if (track == L"main")
    {
        if (playing)
        {
            if (optionsVolume > 0.0f)
            {
                {
                    ECBase::ECString name(L"audio_categories/ducking/OnExploreMusic");
                    SoundManager::Get()->PlayOneShot(&name, 0, false, 0);
                }
                {
                    ECBase::ECString name(L"audio_categories/ducking/OnCombatMusic");
                    SoundManager::Get()->StopByPath(&name);
                }
            }
            goto checkplaying;
        }
        goto both;
    }
    if (track == L"combat")
    {
        if (!playing)
            goto both;
        if (!(optionsVolume > 0.0f))
            goto checkplaying;
        {
            ECBase::ECString name(L"audio_categories/ducking/OnCombatMusic");
            SoundManager::Get()->PlayOneShot(&name, 0, false, 0);
        }
        {
            const ECBase::ECString &name = ECBase::ECString(L"audio_categories/ducking/OnExploreMusic");
            SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&name));
        }
        goto checkplaying;
    }
    {
        const ECBase::ECString &name = ECBase::ECString(L"audio_categories/ducking/OnCombatMusic");
        SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&name));
    }
    {
        ECBase::ECString name(L"audio_categories/ducking/OnExploreMusic");
        SoundManager::Get()->StopByPath(&name);
    }
checkplaying:
    if (playing)
        goto store;
both: {
    const ECBase::ECString &name = ECBase::ECString(L"audio_categories/ducking/OnCombatMusic");
    SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&name));
}
    {
        const ECBase::ECString &name = ECBase::ECString(L"audio_categories/ducking/OnExploreMusic");
        SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&name));
    }
store:
    seenTrack = track;
    themePlayingSeen = playing;
}
