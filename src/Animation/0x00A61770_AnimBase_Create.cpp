// Candidate for 0x00A61770 AnimBase::Create.

class AnimBase {
public:
    AnimBase();
    char pad0[0x230];
    static AnimBase* Create(int type);
};

class AnimBaseWield : public AnimBase {
public:
    AnimBaseWield();
    char pad1[0x240 - 0x230];
};

class AnimBaseHead : public AnimBase {
public:
    AnimBaseHead();
    char pad1[0x240 - 0x230];
};

class AnimBaseParts : public AnimBase {
public:
    AnimBaseParts();
    char pad1[0x240 - 0x230];
};

class AnimBaseVFX : public AnimBase {
public:
    AnimBaseVFX();
};

// FUNCTION: 0x00A61770
AnimBase* AnimBase::Create(int type)
{
    AnimBase* result = 0;
    switch (type) {
    case 1:
        result = new AnimBase();
        break;
    case 2:
        result = new AnimBaseWield();
        break;
    case 4:
        result = new AnimBaseHead();
        break;
    case 8:
        result = new AnimBaseParts();
        break;
    case 0x10:
        result = new AnimBaseVFX();
        break;
    }
    return result;
}
