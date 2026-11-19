// Candidate for 0x007A1650 EffectsManager::ApplyAllEffects.

namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
};

class EffectsManager {
public:
    EffectsManager();
    void ApplyAllEffects(void* holder);
    void ForEachMatchingEffect(void* holder, void* filter, void* callback);
    static int ApplyEffect(void* holder, void* effect);
};

class VirtHolder {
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
    virtual void vfA();
    virtual void vfB();
    virtual void vfC();
    virtual void Flush();
};

// FUNCTION: 0x007A1650
void EffectsManager::ApplyAllEffects(void* holder)
{
    EffectMatcherVector first(0);
    {
        EffectMatcherVector second(0);
        ForEachMatchingEffect(holder, &second, (void*)ApplyEffect);
    }
    ((VirtHolder*)holder)->Flush();
}
