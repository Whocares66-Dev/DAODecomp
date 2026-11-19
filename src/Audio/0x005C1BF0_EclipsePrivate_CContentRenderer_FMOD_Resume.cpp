namespace FMOD {
class ChannelGroup {
public:
    static int __stdcall setPaused(ChannelGroup* group, int paused);
};
}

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
        int* group = (int*)GetReverbChannelGroup(0);
        if (group != 0 && *group != 0) {
            FMOD::ChannelGroup::setPaused((FMOD::ChannelGroup*)*group, 0);
        }
    }
}
