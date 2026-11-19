#include <windows.h>
#include <new>

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x38];
    CContent_FMOD();
};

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
