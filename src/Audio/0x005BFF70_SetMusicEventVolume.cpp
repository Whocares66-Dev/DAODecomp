#include <windows.h>

namespace FMOD {
struct Event {
    static int __stdcall getVolume(void* event, float* volume);
    static int __stdcall setVolume(void* event, float volume);
};
}

// FUNCTION: 0x005BFF70
void __stdcall SetMusicEventVolume(void* event, float volume)
{
    if (event != 0) {
        float cur = 1.0f;
        if (FMOD::Event::getVolume(event, &cur) == 0 && cur != volume) {
            FMOD::Event::setVolume(event, volume);
        }
    }
}
