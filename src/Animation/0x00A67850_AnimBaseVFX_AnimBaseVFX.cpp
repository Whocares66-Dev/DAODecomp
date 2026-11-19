// Candidate for 0x00A67850 AnimBaseVFX::~AnimBaseVFX. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimBase {
public:
    virtual ~AnimBase();  // slot 0 (+0x0)
    char pad0[0x230];
};

class AnimBaseVFX : public AnimBase {
public:
    virtual ~AnimBaseVFX();  // override: slot 0 (+0x0)
};

// FUNCTION: 0x00A67850
AnimBaseVFX::~AnimBaseVFX()
{
}
