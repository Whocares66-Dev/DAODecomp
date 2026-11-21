class SoundEventInstance {
public:
    bool IsPlaying(int arg);
    bool GetLengthMs(void* a, void* b);
};

class SlotAnim {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual bool s9();
    virtual float s10();
};

class SlotModel {
public:
    virtual void s0();
    virtual void s1();
    virtual SlotAnim* s2();
};

class SlotLod {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual SlotModel* s24();
};

class AnimModelLods {
public:
    char pad0[4];
    SlotLod* field4;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x1ac - 0x1c];
    SoundEventInstance* voiceEvent;

    float GetVoiceLength();
};

// FUNCTION: 0x00A5D4D0
float AnimBase::GetVoiceLength()
{
    SlotLod* lod = modelLods->field4;
    if (lod != 0) {
        SlotModel* m = lod->s24();
        if (m != 0) {
            SlotAnim* a = m->s2();
            if (a != 0 && a->s9()) {
                return a->s10();
            }
        }
    }
    if (voiceEvent != 0) {
        if (voiceEvent->IsPlaying(1)) {
            union {
                __int64 q;
                struct { unsigned lo; unsigned hi; } p;
            } len;
            len.p.lo = 0;
            len.p.hi = 0;
            if (voiceEvent->GetLengthMs(&len, 0)) {
                return (float)((double)(unsigned __int64)len.q / 1000.0);
            }
        }
    }
    return 0.0f;
}
