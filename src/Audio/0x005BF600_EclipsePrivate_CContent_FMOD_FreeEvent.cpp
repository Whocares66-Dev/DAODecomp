namespace FMOD {
class Event {
public:
    static int __stdcall getParentGroup(Event* ev, void** group);
    static int __stdcall stop(Event* ev, int immediate);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    char pad0[0xA8];
    FMOD::Event* unkA8;
    bool FreeEvent();
};
}

// FUNCTION: 0x005BF600
bool EclipsePrivate::CContent_FMOD::FreeEvent()
{
    if (unkA8 == 0)
        return true;
    void* group;
    if (FMOD::Event::getParentGroup(unkA8, &group) == 0) {
        FMOD::Event::stop(unkA8, 0);
        typedef int (__stdcall *GroupFn)(void*, FMOD::Event*, int);
        GroupFn* vt = *(GroupFn**)group;
        if (vt[2](group, unkA8, 1) == 0) {
            unkA8 = 0;
            return true;
        }
    }
    return false;
}
