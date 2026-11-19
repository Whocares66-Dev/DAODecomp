class EffectTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int GetTargetState();
};

class EffectObject {
public:
    int pad0[10];
    int state;   // +0x28
};

class EffectsHolder {
public:
    static unsigned char __cdecl ShouldStartEffectVisual(void* effect, void* target);
};

// FUNCTION: 0x007C4A60
unsigned char __cdecl EffectsHolder::ShouldStartEffectVisual(void* effect, void* target)
{
    if (((EffectObject*)effect)->state == 1) {
        int r = ((EffectTarget*)target)->GetTargetState();
        if (r > 2) {
            return 0;
        }
    }
    return 1;
}
