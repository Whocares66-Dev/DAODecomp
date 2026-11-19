namespace FMOD {
typedef unsigned int FMOD_RESULT;
class Event {
public:
    static FMOD_RESULT __stdcall getState(Event* event, unsigned int* state);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x2A];
    FMOD::Event* unkA8;
    bool HasEvent(bool flag);
    bool IsPlaying(bool needChannels);
};
}

// FUNCTION: 0x005C0590
bool EclipsePrivate::CContent_FMOD::IsPlaying(bool needChannels)
{
    if (HasEvent(false)) {
        unsigned int state;
        if (FMOD::Event::getState(unkA8, &state) == 0 && (state & 4) == 0 && (state & 8) != 0) {
            if (!needChannels) {
                return true;
            }
            if ((state & 0x10) != 0) {
                return true;
            }
        }
    }
    return false;
}
