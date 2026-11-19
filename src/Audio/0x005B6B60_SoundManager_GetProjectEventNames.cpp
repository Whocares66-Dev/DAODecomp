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
    virtual bool GetProjectEventNames(void* a, void* b);
};
}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool GetProjectEventNames(void* a, void* b);
};

// FUNCTION: 0x005B6B60
bool SoundManager::GetProjectEventNames(void* a, void* b)
{
    if (renderer != 0) {
        return renderer->GetProjectEventNames(a, b);
    }
    return false;
}
