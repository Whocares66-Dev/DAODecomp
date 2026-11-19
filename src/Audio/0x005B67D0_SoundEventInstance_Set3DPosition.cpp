namespace EclipsePrivate {
class CContent {
public:
    virtual void vf00() {}
    virtual void vf01() {}
    virtual void vf02() {}
    virtual void vf03() {}
    virtual void vf04() {}
    virtual void vf05() {}
    virtual void vf06() {}
    virtual void vf07() {}
    virtual void vf08() {}
    virtual void vf09() {}
    virtual void vf0A() {}
    virtual void vf0B() {}
    virtual void vf0C() {}
    virtual void vf0D() {}
    virtual void vf0E() {}
    virtual void vf0F() {}
    virtual void vf10() {}
    virtual void vf11() {}
    virtual void vf12() {}
    virtual void vf13() {}
    virtual void vf14() {}
    virtual void vf15() {}
    virtual void vf16() {}
    virtual void vf17() {}
    virtual void vf18() {}
    virtual void Set3DPosition(void* position);
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void Set3DPosition(void* position);
};

// FUNCTION: 0x005B67D0
void SoundEventInstance::Set3DPosition(void* position)
{
    if (content)
        content->Set3DPosition(position);
}
