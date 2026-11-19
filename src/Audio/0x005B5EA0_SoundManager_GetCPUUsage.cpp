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
    virtual bool GetCPUUsage(void* dsp, void* stream, void* update, void* total);
};
}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool GetCPUUsage(void* dsp, void* stream, void* update, void* total);
};

// FUNCTION: 0x005B5EA0
bool SoundManager::GetCPUUsage(void* dsp, void* stream, void* update, void* total)
{
    if (renderer != 0) {
        return renderer->GetCPUUsage(dsp, stream, update, total);
    }
    return false;
}
