class CCCreature {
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
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void Play(int value, float a, float b, unsigned char c);
    int AnimationStepLength(unsigned int value);
};

struct EffectBuf {
    int pad[9];
    float f24;
    unsigned char b28;
};

struct P2 {
    int pad[3];
    int a0c;
    int pad2;
    int a14;
};

class CSSubActionHandler {
public:
    static void __cdecl ApplyAnimationPlacement(void *creature, int ms, void *placement);
    static void __cdecl PlayClipTimed(CCCreature *creature, int p2, unsigned int value, void *out);
};

// FUNCTION: 0x007A4D50
void __cdecl CSSubActionHandler::PlayClipTimed(CCCreature *creature, int p2, unsigned int value, void *out)
{
    int ms = creature->AnimationStepLength(value);
    ApplyAnimationPlacement(creature, ms, out);
    EffectBuf *e = (EffectBuf *)out;
    float f;
    if (e->f24 < 0.01) {
        f = -1.0f;
    } else {
        f = 3.0f;
    }
    creature->Play(value, 1.0f, f, e->b28);
    P2 *p = (P2 *)p2;
    if (p != 0) {
        p->a14 = p->a0c + ms;
    }
}
