class CGameEffect {
public:
    int GetAnimationPriority();
};

class EffectList {
public:
    CGameEffect* GetDword_0x0();
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual EffectList* vf04();
    virtual void vf08();
    virtual unsigned int GetDefaultEffectFlags();

    int GetTopEffectAnimationPriority();
};

// FUNCTION: 0x0079F270
int EffectsHolder::GetTopEffectAnimationPriority()
{
    int prio = 0;
    EffectList* p = this->vf04();
    if (p) {
        CGameEffect* e = p->GetDword_0x0();
        if (e) {
            prio = e->GetAnimationPriority();
        }
    }
    return prio;
}
