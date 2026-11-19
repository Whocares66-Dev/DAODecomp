namespace FMOD {
class Event {
public:
    static int __stdcall setPaused(Event* event, int paused);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x2A];
    FMOD::Event* event;   // +0xA8
    bool HasEvent(bool create);
    bool Resume();
};
}

// FUNCTION: 0x005C0850
bool EclipsePrivate::CContent_FMOD::Resume()
{
    if (!HasEvent(false))
        return false;
    int result = FMOD::Event::setPaused(event, 0);
    return result == 0;
}
