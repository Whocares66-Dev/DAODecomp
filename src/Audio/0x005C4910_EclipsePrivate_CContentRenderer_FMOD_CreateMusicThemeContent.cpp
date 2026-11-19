#include <windows.h>

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    CMusicThemeContent_FMOD();
private:
    char pad[0x160];
};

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
