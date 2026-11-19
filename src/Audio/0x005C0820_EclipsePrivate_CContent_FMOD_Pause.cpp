namespace FMOD {
class Event {
public:
    static int __stdcall setPaused(Event* ev, int paused);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x2A];
    FMOD::Event* unkA8;
    bool HasEvent(bool flag);
    bool Pause();
};
}

// FUNCTION: 0x005C0820
bool EclipsePrivate::CContent_FMOD::Pause()
{
    if (!HasEvent(false)) {
        return false;
    }
    int result = FMOD::Event::setPaused(unkA8, 1);
    return result == 0;
}
