namespace FMOD {
class Event {
public:
    static int __stdcall getChannelGroup(Event* self, void** group);
};
}

bool GetChannelGroupPositionMs(void* group, unsigned int* posMs);

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool HasEvent(bool anyState);
    bool GetPlaybackPositionMs(unsigned long long* outMs);
    int pad0[0x2A];
    FMOD::Event* unkA8;
};
}

// FUNCTION: 0x005C05F0
bool EclipsePrivate::CContent_FMOD::GetPlaybackPositionMs(unsigned long long* outMs)
{
    unsigned int group;
    unsigned int pos;
    if (HasEvent(false)) {
        if (FMOD::Event::getChannelGroup(unkA8, (void**)&group) == 0) {
            if (group != 0) {
                bool ok = GetChannelGroupPositionMs((void*)group, &pos);
                if (ok) {
                    *outMs = pos;
                }
                return ok;
            }
        }
    }
    return false;
}
