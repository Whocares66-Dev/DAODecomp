namespace FMOD {
struct Event {
    static int __stdcall getPropertyByIndex(Event* ev, int index, void* value, int unused);
    static int __stdcall setPropertyByIndex(Event* ev, int index, void* value, int unused);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x2A];
    FMOD::Event* unkA8;
    bool HasEvent(bool anyState);
    bool SetCustomRolloffMaxDistance(float maxDistance);
};
}

// FUNCTION: 0x005C0790
bool EclipsePrivate::CContent_FMOD::SetCustomRolloffMaxDistance(float maxDistance)
{
    if (HasEvent(false)) {
        unsigned int flags;
        FMOD::Event::getPropertyByIndex(unkA8, 0x10, &flags, 1);
        if ((flags & 0x4000000) != 0) {
            float scale = 1.0f;
            FMOD::Event::getPropertyByIndex(unkA8, 0x12, &scale, 0);
            maxDistance = maxDistance / scale;
            int r = FMOD::Event::setPropertyByIndex(unkA8, 0x12, &maxDistance, 1);
            return r == 0;
        }
    }
    return false;
}
