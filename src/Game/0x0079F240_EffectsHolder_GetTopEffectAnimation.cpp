class Stub {
public:
    Stub* GetDword_0x0();
    unsigned int GetDword_0x34();
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual Stub* vf04();
    virtual void vf08();
    virtual unsigned int GetDefaultEffectFlags();
    unsigned int GetTopEffectAnimation();
};

// FUNCTION: 0x0079F240
unsigned int EffectsHolder::GetTopEffectAnimation()
{
    unsigned int r = 0;
    Stub* p = vf04();
    if (p != 0) {
        Stub* q = p->GetDword_0x0();
        if (q != 0) {
            r = q->GetDword_0x34();
        }
    }
    return r;
}
