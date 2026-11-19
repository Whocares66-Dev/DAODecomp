class SoundEventInstance {
public:
    void Stop(unsigned char immediate);
};

class CCSoundObject {
public:
    char pad0[0x440];
    SoundEventInstance* eventInstance;  // +0x440
    char pad1[0x4A1 - 0x444];
    unsigned char playingAsked;         // +0x4A1

    void Stop();
};

// FUNCTION: 0x007C1FF0
void CCSoundObject::Stop()
{
    if (eventInstance != 0) {
        playingAsked = 0;
        eventInstance->Stop(0);
    }
}
