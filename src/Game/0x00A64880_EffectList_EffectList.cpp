// Candidate for 0x00A64880 EffectList::EffectList. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template <class T>
struct vector {
    explicit vector(unsigned int count);
};
}

class CGameEffect;

class EffectList {
public:
    EffectList();

    CGameEffect* topAnimationEffect;
    std::vector<CGameEffect*> effects;
};

// FUNCTION: 0x00A64880
EffectList::EffectList() : topAnimationEffect(0), effects(0) {
}
