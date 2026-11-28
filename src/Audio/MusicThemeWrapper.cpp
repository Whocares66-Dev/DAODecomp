#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"
#include "EclipsePrivate/CMusicThemeContent_FMOD.h"
#include "EclipsePrivate/CContentRenderer.h"
#include "SoundManager.h"

// From src/Audio/0x005B6CF0_MusicThemeWrapper_MusicThemeWrapper.cpp
// FUNCTION: 0x005B6CF0
MusicThemeWrapper::~MusicThemeWrapper()
{
    if (content != 0)
    {
        delete content;
        content = 0;
    }
}

// From src/Audio/0x005B6D10_MusicThemeWrapper_Restart.cpp
// FUNCTION: 0x005B6D10
void MusicThemeWrapper::Restart()
{
    if (content != 0)
        content->Restart();
}

// From src/Audio/0x005B6D20_MusicThemeWrapper_SetTheme.cpp
// FUNCTION: 0x005B6D20
bool MusicThemeWrapper::SetTheme(const ECBase::ECString &name, int delay)
{
    if (content != 0)
        return content->SetTheme(name, delay);
    return false;
}

// From src/Audio/0x005B6D40_MusicThemeWrapper_SetTrack.cpp
// FUNCTION: 0x005B6D40
bool MusicThemeWrapper::SetTrack(ECBase::ECString *track, bool flag, bool force)
{
    if (content != 0)
        return content->SetTrack(track, flag, force);
    return false;
}

// From src/Audio/0x005B6D60_MusicThemeWrapper_Update.cpp
// FUNCTION: 0x005B6D60
void MusicThemeWrapper::Update(float dt, bool mode)
{
    if (content != 0)
        content->Update(dt, mode);
}

// From src/Audio/0x005B6D80_MusicThemeWrapper_SetVolume.cpp
// FUNCTION: 0x005B6D80
void MusicThemeWrapper::SetVolume(float volume)
{
    if (content != 0)
        content->SetVolume(volume);
}

// From src/Audio/0x005B6DA0_MusicThemeWrapper_Stop.cpp
// FUNCTION: 0x005B6DA0
void MusicThemeWrapper::Stop(int arg)
{
    if (content != 0)
        content->Stop(arg);
}

// From src/Audio/0x005B6DB0_MusicThemeWrapper_GetReturnToMainOnEnd.cpp
// FUNCTION: 0x005B6DB0
bool MusicThemeWrapper::GetReturnToMainOnEnd()
{
    if (content != 0)
        return content->GetReturnToMainOnEnd();
    return false;
}

// From src/Audio/0x005B6DC0_MusicThemeWrapper_IsPlaying.cpp
// FUNCTION: 0x005B6DC0
bool MusicThemeWrapper::IsPlaying(bool needChannels)
{
    if (content != 0)
        return content->IsPlaying(needChannels);
    return false;
}

// From src/Audio/0x005B6DE0_MusicThemeWrapper_HasTrackEnded.cpp
// FUNCTION: 0x005B6DE0
bool MusicThemeWrapper::HasTrackEnded()
{
    if (content != 0)
        return content->HasTrackEnded();
    return false;
}

// From src/Audio/0x005B6DF0_MusicThemeWrapper_SetMusicState.cpp
// FUNCTION: 0x005B6DF0
bool MusicThemeWrapper::SetMusicState(float state)
{
    if (content != 0)
        return content->SetMusicState(state);
    return false;
}

// From src/Audio/0x005B6E10_MusicThemeWrapper_GetCurrentTrackName.cpp
// FUNCTION: 0x005B6E10
bool MusicThemeWrapper::GetCurrentTrackName(ECBase::ECString *outName)
{
    if (content != 0)
        return content->GetCurrentTrackName(outName);
    return false;
}

// FUNCTION: 0x005B9710
MusicThemeWrapper::MusicThemeWrapper()
{
    content = 0;
    if (SoundManager::Get()->renderer != 0)
    {
        content = SoundManager::Get()->renderer->CreateMusicThemeContent();
    }
}
