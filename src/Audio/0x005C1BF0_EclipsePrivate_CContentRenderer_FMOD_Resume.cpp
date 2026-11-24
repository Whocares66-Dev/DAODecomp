#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

extern char g_fmodUp;
void* __cdecl GetReverbChannelGroup(unsigned int index);

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    void Resume();
};
}

// FUNCTION: 0x005C1BF0
void EclipsePrivate::CContentRenderer_FMOD::Resume()
{
    if (g_fmodUp != 0) {
        FMOD::ChannelGroup** group = (FMOD::ChannelGroup**)GetReverbChannelGroup(0);
        if (group != 0 && *group != 0) {
            (*group)->setPaused(false);
        }
    }
}
