namespace EffectMatcher {
typedef bool (*Fn)(void*);
bool IsSync(void* effect);
}

namespace std {
template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    int unk0C;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(EffectMatcher::Fn matcher, int a, bool b);
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
    void RemoveMatchingEffects(void* matcherVector, bool includeProtected);
    void RemoveSyncEffects();
};

// FUNCTION: 0x007A0DC0
void EffectsHolder::RemoveSyncEffects()
{
    EffectMatcherVector filter(EffectMatcher::IsSync, 0, false);
    RemoveMatchingEffects(&filter, false);
}
