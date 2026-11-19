#include <windows.h>

namespace FMOD {
struct EventParameter {
    void __stdcall setValue(float v);
};
struct Event {
    static int __stdcall getParameter(Event* e, const char* name, EventParameter** out);
};
}

// FUNCTION: 0x005C0110
void __stdcall SetMusicStateParameter(FMOD::Event* ev, float value)
{
    if (ev) {
        FMOD::EventParameter* p;
        if (FMOD::Event::getParameter(ev, "music_state", &p) == 0) {
            p->setValue(value);
        }
    }
}
