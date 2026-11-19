// Candidate for 0x00A67180 AnimBaseWield::SetFlaggedMeshValue.

class AnimModelLods {
public:
    char pad0[4];
    void* currentModel;
};

class AnimBase {
public:
    virtual ~AnimBase();
    bool SetMeshes28(void* model, int value);
    bool SetFlaggedMeshValue(int v);
};

class AnimBaseWield : public AnimBase {
public:
    virtual bool SetFlaggedMeshValue(int v);
    char pad0[0x230 - 4];
    AnimModelLods* weaponLods[2];
};

// FUNCTION: 0x00A67180
bool AnimBaseWield::SetFlaggedMeshValue(int v)
{
    bool result = true;
    AnimModelLods** p = weaponLods;
    int n = 2;
    do {
        if (*p != 0 && (*p)->currentModel != 0) {
            bool ok = AnimBase::SetMeshes28((*p)->currentModel, v);
            result = result & ok;
        }
        ++p;
        --n;
    } while (n != 0);
    bool r = AnimBase::SetFlaggedMeshValue(v);
    r &= result;
    return r;
}
