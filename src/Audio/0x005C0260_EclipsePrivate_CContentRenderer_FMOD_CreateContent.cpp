#include <windows.h>
#include <new>
#include "EclipsePrivate/CContent_FMOD.h"  // verified class header (tools/adopt.py)

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    void* CreateContent();
};
}

// FUNCTION: 0x005C0260
void* EclipsePrivate::CContentRenderer_FMOD::CreateContent()
{
    return new CContent_FMOD();
}
