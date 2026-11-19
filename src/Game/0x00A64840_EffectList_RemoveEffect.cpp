namespace Core {
template <class T>
struct VectorStub {
    void VectorRemoveValue(void* value);
};
}

namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CGameEffect {
public:
    virtual ~CGameEffect();
};

class EffectList {
public:
    void RemoveEffect(void** effect);
    CGameEffect* FindTopAnimationEffect();

    CGameEffect* topAnimationEffect;
    std::vector<CGameEffect*> effects;
};

// FUNCTION: 0x00A64840
void EffectList::RemoveEffect(void** effect) {
    if (*effect != 0) {
        reinterpret_cast<Core::VectorStub<void*>*>(&effects)->VectorRemoveValue(effect);
        if (topAnimationEffect == *effect) {
            topAnimationEffect = FindTopAnimationEffect();
        }
        if (*effect != 0) {
            delete (CGameEffect*)*effect;
            *effect = 0;
        }
    }
}
