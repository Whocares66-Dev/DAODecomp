// The original translation unit of the object 0x005BDD40..0x005BDDB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif
#include <windows.h>
#include <fmod.hpp>
#include <fmod_event.hpp>
#include "EclipsePrivate/CContentRenderer_FMOD.h"

// FUNCTION: 0x005BDD40
EclipsePrivate::CContentRenderer *EclipsePrivate::CreateContentRenderer_FMOD()
{
    return new CContentRenderer_FMOD();
}
