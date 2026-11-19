namespace EclipsePrivate {
class CContentRenderer {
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
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual unsigned int ReturnZero_60();
    virtual bool ReturnFalse_64(void* name);
};
}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool GetSpeakerModeName(void* name);
};

// FUNCTION: 0x005B60D0
bool SoundManager::GetSpeakerModeName(void* name)
{
    if (renderer != 0) {
        return renderer->ReturnFalse_64(name);
    }
    return false;
}
