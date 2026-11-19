namespace FMOD {
class Event {
public:
    static int __stdcall getState(Event* ev, unsigned int* state);
};
}

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    char pad0[0x44];
    FMOD::Event* unk44;        // +0x44
    FMOD::Event* unk48;        // +0x48
    char pad1[0x128 - 0x4c];
    int unk128;                // +0x128
    bool HasTrackEnded();
};
}

// FUNCTION: 0x005C0200
bool EclipsePrivate::CMusicThemeContent_FMOD::HasTrackEnded()
{
    if (unk128 != 8)
        return false;
    if (unk44 != 0) {
        unsigned int state;
        if (FMOD::Event::getState(unk44, &state) == 0 && (state & 0x10) != 0)
            return false;
    }
    if (unk48 != 0) {
        unsigned int state;
        if (FMOD::Event::getState(unk48, &state) == 0 && (state & 0x10) != 0)
            return false;
    }
    return true;
}
