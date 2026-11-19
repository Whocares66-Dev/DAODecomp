// best attempt, score 0 (0 = match), sol, from a run that did not finish (no-result: rate limited: codex usage limit: The inlined-constructor test produced a byte match, including the cleanup state. I’ll c)
namespace std {
template<class T>
struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void _Tidy() throw();

};
}

namespace EffectMatcher {
    bool DurationTypeIs(void* effect, int type);
}

struct EffectMatcherDesc {
    void* fn;
    int durationType;
    unsigned char flag;
};

class EffectMatcherVector : public std::vector<void*> {
public:
    int unk0C;
    ~EffectMatcherVector() { _Tidy(); }
    EffectMatcherVector(unsigned int count);
    void PushBack(EffectMatcherDesc* desc);
};

class EffectsHolder { public: virtual ~EffectsHolder(); void RemoveMatchingEffects(EffectMatcherVector*, bool); };
class SEffectsHolder : public EffectsHolder {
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
    virtual void GetAnimation();

    void RemoveDeathEffects();
};

struct DeathEffectMatchers {
    EffectMatcherVector matchers;
    __forceinline DeathEffectMatchers() : matchers(0) {
        EffectMatcherDesc desc;
        desc.fn = (void*)EffectMatcher::DurationTypeIs;
        desc.durationType = 6;
        desc.flag = 0;
        matchers.PushBack(&desc);
    }
    ~DeathEffectMatchers() throw() {}
};
// FUNCTION: 0x007A0D30
void SEffectsHolder::RemoveDeathEffects()
{
    DeathEffectMatchers matchers;
    RemoveMatchingEffects(&matchers.matchers, true);
}

