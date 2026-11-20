namespace std {
template<class T> struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    int unk0C;
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

struct EffectMatcher {
    void* fn;
    int id;
    bool flag;
    EffectMatcher(int effectId) {
        fn = (void*)&EffectMatcher::IdIs;
        id = effectId;
        flag = false;
    }
    static void IdIs();
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(const EffectMatcher& matcher);
};

// The original's EH states (0 after the base ctor, 1 once the whole object is built) prove an
// inlined constructor of a class derived from EffectMatcherVector that pushes one matcher.
// Its real name is unknown (it has no code of its own); IdMatchers is a placeholder.
struct IdMatchers : public EffectMatcherVector {
    __forceinline IdMatchers(int effectId) : EffectMatcherVector(0) {
        PushBack(EffectMatcher(effectId));
    }
};

class EffectsHolder { public: void RemoveMatchingEffects(EffectMatcherVector*, bool); };
class SEffectsHolder : public EffectsHolder {
public:
    void RemoveEffectById(int effectId);
};

// FUNCTION: 0x007A1740
void SEffectsHolder::RemoveEffectById(int effectId)
{
    IdMatchers matchers(effectId);
    RemoveMatchingEffects(&matchers, false);
}
