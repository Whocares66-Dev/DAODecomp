#include <windows.h>

namespace FMOD {
struct Event {
    static void __stdcall setPaused(void* self, bool paused);
    static void __stdcall stop(void* self, bool immediate);
};
}

// FUNCTION: 0x005BFEA0
void __stdcall StopMusicEvent(void* event, bool immediate)
{
    if (event != 0) {
        FMOD::Event::setPaused(event, false);
        FMOD::Event::stop(event, immediate);
    }
}
