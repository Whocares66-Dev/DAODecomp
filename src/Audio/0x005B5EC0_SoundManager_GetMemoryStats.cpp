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
    virtual void GetMemoryStats(int* current, int* maximum);
};
}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    void GetMemoryStats(int* current, int* maximum);
};

// FUNCTION: 0x005B5EC0
void SoundManager::GetMemoryStats(int* current, int* maximum)
{
    if (renderer == 0) {
        if (current != 0) {
            *current = -1;
        }
        if (maximum != 0) {
            *maximum = -1;
        }
        return;
    }
    renderer->GetMemoryStats(current, maximum);
}
