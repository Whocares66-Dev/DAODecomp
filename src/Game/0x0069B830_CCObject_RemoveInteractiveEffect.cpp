namespace std {
template <class T>
class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectMatcher {
public:
    void* pred;
    int arg;
    unsigned char flag;
    static void TypeIs();
    static void DurationTypeIs();
    static void InvalidWordIs();
};

class EffectMatcherVector {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(EffectMatcher* m);
    std::vector<void*> vec;
};

class EffectsHolder {
public:
    void RemoveMatchingEffects(void* matcherVector, bool includeProtected);
};

class CCObject {
public:
    int pad0[0x1c];
    EffectsHolder fx;
    void RemoveInteractiveEffect();
};

// FUNCTION: 0x0069B830
void CCObject::RemoveInteractiveEffect()
{
    EffectMatcherVector v(0);
    EffectMatcher m;
    m.pred = (void*)&EffectMatcher::TypeIs;
    m.arg = 2;
    m.flag = 0;
    v.PushBack(&m);
    m.pred = (void*)&EffectMatcher::DurationTypeIs;
    m.arg = 5;
    m.flag = 0;
    v.PushBack(&m);
    m.pred = (void*)&EffectMatcher::InvalidWordIs;
    m.arg = 0;
    m.flag = 0;
    v.PushBack(&m);
    fx.RemoveMatchingEffects(&v, true);
}
