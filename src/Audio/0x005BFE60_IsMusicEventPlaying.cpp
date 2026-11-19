#include <windows.h>

namespace FMOD {
class Event {
public:
    static int __stdcall getState(void* event, unsigned* state);
};
}

// FUNCTION: 0x005BFE60
bool __stdcall IsMusicEventPlaying(void* event, bool needChannels)
{
    if (event == 0)
        return false;
    int res = FMOD::Event::getState(event, (unsigned*)&event);
    if (res != 0)
        return false;
    unsigned char flags = *(unsigned char*)&event;
    bool result = false;
    if (needChannels != (res != 0)) {
        if (!(flags & 8))
            return false;
        if (flags & 0x10)
            result = true;
    } else {
        if (flags & 0x18)
            result = true;
    }
    if (!result)
        return false;
    return true;
}
