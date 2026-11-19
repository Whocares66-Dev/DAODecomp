class ScriptBackend {
public:
    void MakeEffectFilter(bool (*matcher)(void*), int a, int b);
};

namespace std {
template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    int unk0C;
    vector(bool (*matcher)(void*), int a, int b) {
        ((ScriptBackend*)this)->MakeEffectFilter(matcher, a, b);
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
    void RemoveMatchingEffects(void* matcherVector, bool includeProtected);
    void RemoveSyncEffects();
};

namespace EffectMatcher {
bool IsSync(void* effect);
}

// FUNCTION: 0x007A0DC0
void EffectsHolder::RemoveSyncEffects()
{
    std::vector<void*> filter(EffectMatcher::IsSync, 0, 0);
    RemoveMatchingEffects(&filter, false);
}
