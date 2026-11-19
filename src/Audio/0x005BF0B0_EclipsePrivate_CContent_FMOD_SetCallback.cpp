#include <windows.h>

namespace FMOD {
class Event {
public:
    static int __stdcall setCallback(Event* event, void* callback, void* userData);
};
}

int __stdcall FMODEventCallback(void* event, int type, void* param1, void* param2, void* userData);

namespace EclipsePrivate {
class CContent_FMOD {
public:
    virtual ~CContent_FMOD();
    int pad0[0x29];
    FMOD::Event* unkA8;
    bool SetCallback(bool enable);
};
}

// FUNCTION: 0x005BF0B0
bool EclipsePrivate::CContent_FMOD::SetCallback(bool enable)
{
    if (unkA8 != 0) {
        int result;
        if (enable) {
            result = FMOD::Event::setCallback(unkA8, (void*)FMODEventCallback, (void*)this);
        } else {
            result = FMOD::Event::setCallback(unkA8, 0, 0);
        }
        if (result == 0) {
            return true;
        }
    }
    return false;
}
