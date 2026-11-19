namespace FMOD {
class Event {
public:
    static int __stdcall getState(Event* ev, unsigned char* state);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x2A];
    FMOD::Event* unkA8;
    bool HasEvent(bool anyState);
};
}

// FUNCTION: 0x005BF590
bool EclipsePrivate::CContent_FMOD::HasEvent(bool anyState)
{
    if (unkA8 == 0) {
        return false;
    }
    if (anyState) {
        return true;
    }
    unsigned char state;
    if (FMOD::Event::getState(unkA8, &state) != 0) {
        return false;
    }
    bool r = (bool)(~(state >> 2) & 1);
    return r;
}
