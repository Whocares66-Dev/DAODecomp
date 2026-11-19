// Candidate for 0x005C0060 SetMusicEventPitch.

namespace FMOD {
struct Event {
    static int __stdcall getPitch(void* event, float* pitch, unsigned units);
    static int __stdcall setPitch(void* event, float pitch, unsigned units);
};
}

// FUNCTION: 0x005C0060
void __stdcall SetMusicEventPitch(void* event, float pitch)
{
    if (event != 0) {
        float cur = 1.0f;
        if (FMOD::Event::getPitch(event, &cur, 0) == 0 && cur != pitch) {
            FMOD::Event::setPitch(event, pitch, 0);
        }
    }
}
