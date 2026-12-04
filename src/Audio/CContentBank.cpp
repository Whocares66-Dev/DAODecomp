// The original translation unit of the object 0x005BDFD0..0x005BE210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif
#include <windows.h>
#include <fmod.hpp>
#include <fmod_event.hpp>
#include <math.h>
#include <new>

#include "EclipsePrivate/CContentBank.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
#include "ECBase/ECDynArray.h"
#include "ECMemory/Pools.h"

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
