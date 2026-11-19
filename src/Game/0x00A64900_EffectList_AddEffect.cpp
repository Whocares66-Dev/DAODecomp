namespace std {
template <class T>
struct vector {
    void push_back(T& value);
};
}

class CGameEffect {
public:
    int GetAnimationPriority();
    int pad0[0x48 / 4];
    int invalid;
};

class EffectList {
public:
    void AddEffect(CGameEffect* effect);

    CGameEffect* topAnimationEffect;
    std::vector<CGameEffect*> effects;
};

// FUNCTION: 0x00A64900
void EffectList::AddEffect(CGameEffect* effect) {
    CGameEffect* e = effect;
    if (e != 0) {
        effects.push_back(effect);
        int priority = e->GetAnimationPriority();
        if (priority > 0 && e->invalid == 0) {
            if (topAnimationEffect == 0 || topAnimationEffect->GetAnimationPriority() <= priority) {
                topAnimationEffect = e;
            }
        }
    }
}
