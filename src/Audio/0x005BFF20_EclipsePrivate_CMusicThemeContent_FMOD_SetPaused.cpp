namespace FMOD {
class Event;
}

namespace FMOD {
class Event {
public:
    static int __stdcall setPaused(Event* ev, int paused);
};
}

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    char pad0[0x2c];
    int unk2C;                 // +0x2C
    int unk30;                 // +0x30
    int unk34;                 // +0x34
    int unk38;                 // +0x38
    void SetPaused(int paused);
};
}

// FUNCTION: 0x005BFF20
void EclipsePrivate::CMusicThemeContent_FMOD::SetPaused(int paused)
{
    if (unk2C != 0)
        FMOD::Event::setPaused((FMOD::Event*)unk2C, paused);
    if (unk30 != 0)
        FMOD::Event::setPaused((FMOD::Event*)unk30, paused);
    if (unk34 != 0)
        FMOD::Event::setPaused((FMOD::Event*)unk34, paused);
    if (unk38 != 0)
        FMOD::Event::setPaused((FMOD::Event*)unk38, paused);
}
