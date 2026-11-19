class EffectList {
public:
    unsigned int GetEffectFlags();
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
    virtual EffectList* vf08();
    virtual unsigned int GetDefaultEffectFlags();
    unsigned int GetEffectsFlags();
};

// FUNCTION: 0x00A64740
unsigned int EffectsHolder::GetEffectsFlags()
{
    unsigned int flags = GetDefaultEffectFlags();
    EffectList* list = vf08();
    if (list != 0) {
        flags |= list->GetEffectFlags();
    }
    return flags;
}
