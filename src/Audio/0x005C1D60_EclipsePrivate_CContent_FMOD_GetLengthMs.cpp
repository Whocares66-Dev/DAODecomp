namespace FMOD {
struct Event {
    static int __stdcall getChannelGroup(void* ev, void** out);
    static int __stdcall start(void* ev);
    static int __stdcall stop(void* ev, int immediate);
    static int __stdcall setPaused(void* ev, int paused);
    static int __stdcall getInfo(void* ev, void* name, void* type, void* info);
};
struct System {
    static int __stdcall update(void* sys);
};
}

struct FMODEventInfo {
    int unk0;
    int unk4;
    int lengthMs;
    int pad[10];
};

bool __cdecl GetChannelGroupSoundLengthMs(void* channelGroup, unsigned int* outLengthMs);
void* __cdecl memset(void* dst, int value, unsigned int count);
extern void* g_fmodSystem;

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool HasEvent(bool anyState);
    bool GetEventFromSystem(bool flag);
    int pad0[0x2a];
    void* unkA8;
    bool GetLengthMs(unsigned long long* out, bool flag);
};
}

// FUNCTION: 0x005C1D60
bool EclipsePrivate::CContent_FMOD::GetLengthMs(unsigned long long* out, bool flag)
{
    if (!HasEvent(false))
        return false;
    void* channelGroup;
    unsigned int lengthMs;
    FMOD::Event::getChannelGroup(unkA8, &channelGroup);
    if (GetChannelGroupSoundLengthMs(channelGroup, &lengthMs)) {
        *out = lengthMs;
        return true;
    }
    if (flag) {
        FMOD::Event::setPaused(unkA8, 1);
        if (FMOD::Event::start(unkA8) == 0) {
            FMOD::System::update(g_fmodSystem);
            bool ok = GetChannelGroupSoundLengthMs(channelGroup, &lengthMs);
            FMOD::Event::stop(unkA8, 1);
            FMOD::Event::setPaused(unkA8, 0);
            GetEventFromSystem(false);
            if (ok) {
                *out = lengthMs;
                return true;
            }
            return false;
        }
    }
    FMODEventInfo info;
    memset(&info, 0, 0x34);
    if (FMOD::Event::getInfo(unkA8, 0, 0, &info) == 0) {
        if (info.lengthMs < 0) {
            *out = 0;
            return true;
        }
        *out = (unsigned long long)(long long)info.lengthMs;
        return true;
    }
    return false;
}
