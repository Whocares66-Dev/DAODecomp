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
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual bool ReturnFalse(float distance);
};
}

class SoundEventInstance {
public:
    char pad0[0x10];
    float maxDistance;
    char pad1[0x34 - 0x14];
    float distanceScale;
    char pad2[0x70 - 0x38];
    EclipsePrivate::CContent* content;
    bool ApplyMaxDistanceScale();
};

// FUNCTION: 0x005B6AF0
bool SoundEventInstance::ApplyMaxDistanceScale()
{
    if (content != 0) {
        if (content->ReturnFalse(distanceScale * maxDistance))
            return true;
    }
    return false;
}
