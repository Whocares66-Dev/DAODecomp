namespace FMOD {
class Event {
public:
    static void __stdcall setPropertyByIndex(Event* self, int index, void* value, bool immediate);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[6];
    float panLevel;
    int pad1[0x23];
    FMOD::Event* unkA8;
    bool HasEvent(bool flag);
    void Set3DPanLevel(float level);
};
}

// FUNCTION: 0x005C0910
void EclipsePrivate::CContent_FMOD::Set3DPanLevel(float level)
{
    panLevel = level;
    if (HasEvent(true)) {
        FMOD::Event::setPropertyByIndex(unkA8, 0x19, &level, true);
    }
}
