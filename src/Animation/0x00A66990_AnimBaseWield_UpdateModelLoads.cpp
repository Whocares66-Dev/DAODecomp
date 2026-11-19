// Candidate for 0x00A66990 AnimBaseWield::UpdateModelLoads.

class AnimModelLods {
public:
    void PollLoads();
};

class AnimBase {
public:
    void UpdateModelLoads();
};

class AnimBaseWield : public AnimBase {
public:
    char pad0[0x230];
    AnimModelLods* weaponLods[2];
    void UpdateModelLoads();
};

// FUNCTION: 0x00A66990
void AnimBaseWield::UpdateModelLoads()
{
    AnimBase::UpdateModelLoads();
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        (*p)->PollLoads();
        ++p;
    }
}
