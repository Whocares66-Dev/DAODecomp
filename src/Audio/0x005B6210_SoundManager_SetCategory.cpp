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
    virtual bool vf12(void* name, float* gain, float* volume, float* pitch);
};
}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool SetCategory(void* name, float* gain, float* volume, float* pitch);
};

// FUNCTION: 0x005B6210
bool SoundManager::SetCategory(void* name, float* gain, float* volume, float* pitch)
{
    if (renderer) {
        return renderer->vf12(name, gain, volume, pitch);
    }
    return false;
}
