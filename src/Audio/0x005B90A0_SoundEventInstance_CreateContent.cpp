namespace EclipsePrivate {
class CContent;
}

class SoundManagerBackend {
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
    virtual EclipsePrivate::CContent* CreateContent();
};

class SoundManager {
public:
    char pad0[0x90];
    SoundManagerBackend* backend;
    static SoundManager* Get();
};

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void CreateContent();
};

// FUNCTION: 0x005B90A0
void SoundEventInstance::CreateContent()
{
    if (SoundManager::Get()->backend != 0) {
        content = SoundManager::Get()->backend->CreateContent();
        return;
    }
    content = 0;
}
