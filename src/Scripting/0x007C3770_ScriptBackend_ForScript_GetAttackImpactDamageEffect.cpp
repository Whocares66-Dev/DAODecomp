namespace Core {
template<class T>
class VectorHolder {
public:
    void VectorRemoveValue(T& value);
};
}

class CCCombatData {
public:
    int pad0[0x68 / 4];
    Core::VectorHolder<void*> impactEffects;
    void* FindImpactEffect(unsigned int id);
};

class ScriptBackend {
public:
    void* ForScript_GetAttackImpactDamageEffect(void* id);
};

// FUNCTION: 0x007C3770
void* ScriptBackend::ForScript_GetAttackImpactDamageEffect(void* id)
{
    CCCombatData* self = (CCCombatData*)this;
    void* effect = self->FindImpactEffect((unsigned int)id);
    id = effect;
    if (effect != 0) {
        self->impactEffects.VectorRemoveValue(id);
    }
    return effect;
}
