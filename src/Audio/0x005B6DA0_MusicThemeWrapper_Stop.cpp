// Candidate for 0x005B6DA0 MusicThemeWrapper::Stop.

namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void StopAllEvents(int flag);
};
}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;  // +0x0
    void Stop(int arg);
};

// FUNCTION: 0x005B6DA0
void MusicThemeWrapper::Stop(int arg)
{
    if (content != 0) {
        content->StopAllEvents(arg);
    }
}
