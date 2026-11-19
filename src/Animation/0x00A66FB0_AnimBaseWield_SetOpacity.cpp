// Candidate for 0x00A66FB0 AnimBaseWield::SetOpacity

class AnimModelLods {
public:
    char pad0[4];
    void* currentModel;
};

class AnimBase {
public:
    bool ApplyModelOpacity(void* model, float opacity, int flag);
    void SetOpacity(float a, int b);
};

class AnimBaseWield : public AnimBase {
public:
    char pad0[0x230];
    AnimModelLods* weaponLods[2];
    void SetOpacity(float alpha, int flag);
};

// FUNCTION: 0x00A66FB0
void AnimBaseWield::SetOpacity(float alpha, int flag)
{
    for (int i = 0; i < 2; ++i) {
        if (weaponLods[i] != 0 && weaponLods[i]->currentModel != 0) {
            ApplyModelOpacity(weaponLods[i]->currentModel, alpha, flag);
        }
    }
    AnimBase::SetOpacity(alpha, flag);
}
