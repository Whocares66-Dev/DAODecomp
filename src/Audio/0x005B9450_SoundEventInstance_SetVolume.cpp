namespace EclipsePrivate {
class CContent {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void SetVolume(float volume);
};
}

class Audio {
public:
    float DecibelsToGain(float decibels);
};

class SoundManager {
public:
    static Audio* Get();
};

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void SetVolume(float db);
};

// FUNCTION: 0x005B9450
void SoundEventInstance::SetVolume(float db)
{
    if (content != 0) {
        content->SetVolume(SoundManager::Get()->DecibelsToGain(db));
    }
}
