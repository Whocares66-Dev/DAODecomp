// Candidate for 0x005B6530 SoundEventInstance::ApplyEventProperties.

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
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual bool ReturnFalse_94(void* arg);
};
}

struct EventProperties {
    char pad0[0x14];
    int field14;
    char pad1[0x08];
    float field20;
};

class SoundEventInstance {
public:
    char pad0[0x10];
    float maxDistance;
    char pad1[0x4];
    int is3D;
    char pad2[0x70 - 0x1C];
    EclipsePrivate::CContent* content;
    EventProperties* cachedProperties;
    bool ApplyEventProperties();
};

// FUNCTION: 0x005B6530
bool SoundEventInstance::ApplyEventProperties()
{
    EclipsePrivate::CContent* c = content;
    if (c != 0) {
        EventProperties* p = cachedProperties;
        if (p != 0) {
            is3D = p->field14;
            maxDistance = p->field20;
            return c->ReturnFalse_94(p);
        }
    }
    return false;
}
