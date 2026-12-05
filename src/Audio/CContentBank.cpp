// The original translation unit of the object 0x005BDFD0..0x005BE210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AudioPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include <windows.h>
#include <fmod.hpp>
#include <fmod_event.hpp>
#include <math.h>
#include <new>

#include "EclipsePrivate/CContentBank.h"
#include "EclipsePrivate/CMusicThemeContent.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
#include "ECBase/ECDynArray.h"
#include "ECMemory/Pools.h"
#include <memory>

typedef Map<int, ECBase::ECDynArray<int> *>::Tree OwnedVectorTree;
typedef Map<int, int>::Tree IntTree;

template __declspec(noinline) OwnedVectorTree::iterator OwnedVectorTree::_Mybase::erase(iterator, iterator);

// FUNCTION: 0x005BDFD0
EclipsePrivate::CContentBank::CContentBank()
{
    users = 1;
}

// FUNCTION: 0x005BE080
EclipsePrivate::CContentBank::~CContentBank()
{
    users--;
    soundSets.ClearMapOfOwnedVectors();
    lastPlayed.entries.clear();
}

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool EclipsePrivate::CContentBank::GetGroupProperty(ECBase::ECString *, ECBase::ECString *, int *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool EclipsePrivate::CContentBank::Load()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool EclipsePrivate::CContentBank::Precache(bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CContentBank::PrecacheGroup(ECBase::ECString *, bool)
{
    return 0;
}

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

namespace EclipsePrivate
{
// FUNCTION: 0x005BE1C0
ECBase::ECString ReverbChannelGroup::GetName()
{
    return name;
}

} // namespace EclipsePrivate

// FUNCTION: 0x005BE1E0
void *F_CALLBACK FMODMemoryReallocCallback(void *ptr, unsigned int size, FMOD_MEMORY_TYPE type)
{
    return ECMemory::ReallocateOrAllocate(ptr, size);
}

// FUNCTION: 0x005BE200
void F_CALLBACK FMODMemoryFreeCallback(void *ptr, FMOD_MEMORY_TYPE type)
{
    ::operator delete(ptr);
}
