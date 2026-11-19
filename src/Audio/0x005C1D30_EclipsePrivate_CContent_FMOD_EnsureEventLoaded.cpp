namespace FMOD {
class Event;
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[6];
    float panLevel;
    int pad1[0x23];
    FMOD::Event* unkA8;
    bool HasEvent(bool flag);
    bool GetEventFromSystem(bool flag);
    bool EnsureEventLoaded();
};
}

// FUNCTION: 0x005C1D30
bool EclipsePrivate::CContent_FMOD::EnsureEventLoaded()
{
    if (!HasEvent(false)) {
        if (!GetEventFromSystem(false))
            return false;
    }
    return true;
}
