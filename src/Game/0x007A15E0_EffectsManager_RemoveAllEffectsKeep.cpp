// Candidate for 0x007A15E0 EffectsManager::RemoveAllEffectsKeep. Check: python tools/daocheck.py <this file>

namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
};

class EffectsManager {
public:
    void ForEachMatchingEffect(void* holder, void* filter, void* callback);
    void RemoveAllEffectsKeep(void* holder);
    static void RemoveEffectKeep(void* effect);
};

// FUNCTION: 0x007A15E0
void EffectsManager::RemoveAllEffectsKeep(void* holder)
{
    EffectMatcherVector matches(0);
    ForEachMatchingEffect(holder, &matches, (void*)&EffectsManager::RemoveEffectKeep);
}
