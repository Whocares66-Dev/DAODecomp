#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>

void __cdecl ReleaseAudioCategoryTable();
extern FMOD::EventSystem* g_fmodEventSystem;

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    void Shutdown();
private:
    int pad0[0x11];
    FMOD::EventProject* field44;
};
}

// FUNCTION: 0x005C53E0
void EclipsePrivate::CContentRenderer_FMOD::Shutdown()
{
    ReleaseAudioCategoryTable();
    if (g_fmodEventSystem != 0) {
        FMOD::EventProject* project = field44;
        if (project != 0) {
            project->release();
            field44 = 0;
        }
        g_fmodEventSystem->release();
        g_fmodEventSystem = 0;
    }
}
