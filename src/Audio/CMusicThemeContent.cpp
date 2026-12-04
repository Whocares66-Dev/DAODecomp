#include "EclipsePrivate/CMusicThemeContent.h"
#include <memory>

// From
// src/Audio/0x005BE190_EclipsePrivate_CMusicThemeContent_CMusicThemeContent.cpp
// Instantiating construction emits the vftable and its inline destructor in
// this object.
// FUNCTION: 0x005BE190 EclipsePrivate::CMusicThemeContent::~CMusicThemeContent
template void std::allocator<EclipsePrivate::CMusicThemeContent>::construct(EclipsePrivate::CMusicThemeContent *,
                                                                            const EclipsePrivate::CMusicThemeContent &);

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool EclipsePrivate::CMusicThemeContent::SetTrack(ECBase::ECString *, bool, bool)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool EclipsePrivate::CMusicThemeContent::GetReturnToMainOnEnd()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool EclipsePrivate::CMusicThemeContent::HasTrackEnded()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EclipsePrivate::CMusicThemeContent::Update(float, bool)
{
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool EclipsePrivate::CMusicThemeContent::GetCurrentTrackName(ECBase::ECString *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool EclipsePrivate::CMusicThemeContent::IsPlaying(bool)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool EclipsePrivate::CMusicThemeContent::SetMusicState(float)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CMusicThemeContent::GetDebugText(ECBase::ECString *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CMusicThemeContent::SetPaused(bool)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CMusicThemeContent::SetVolume(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CMusicThemeContent::Stop(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EclipsePrivate::CMusicThemeContent::Restart()
{
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CMusicThemeContent::SetTheme(ECBase::ECString const &, int)
{
    return 0;
}
