#include <windows.h>
#include "EclipsePrivate/CMusicThemeContent_FMOD.h"  // verified class header (tools/adopt.py)

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    CMusicThemeContent_FMOD* CreateMusicThemeContent();
};
}

// FUNCTION: 0x005C4910
EclipsePrivate::CMusicThemeContent_FMOD* EclipsePrivate::CContentRenderer_FMOD::CreateMusicThemeContent()
{
    return new CMusicThemeContent_FMOD();
}
