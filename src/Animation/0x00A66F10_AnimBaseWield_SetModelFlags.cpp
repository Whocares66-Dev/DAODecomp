class AnimModelInstance {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual void SetModelFlags(unsigned int bits);
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModelInstance* currentModel;
};

class AnimBase {
public:
    void SetModelFlags(unsigned int bits);
};

class AnimBaseWield : public AnimBase {
public:
    char pad0[0x230];
    AnimModelLods* weaponLods[2];
    void SetModelFlags(unsigned int bits);
};

// FUNCTION: 0x00A66F10
void AnimBaseWield::SetModelFlags(unsigned int bits)
{
    AnimModelLods** p = weaponLods;
    int n = 2;
    do {
        if (*p != 0) {
            AnimModelInstance* m = (*p)->currentModel;
            if (m != 0) {
                m->SetModelFlags(bits);
            }
        }
        ++p;
        --n;
    } while (n != 0);
    AnimBase::SetModelFlags(bits);
}
