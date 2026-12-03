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
bool EclipsePrivate::CMusicThemeContent::SetTrack(ECBase::ECString *,bool,bool)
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
