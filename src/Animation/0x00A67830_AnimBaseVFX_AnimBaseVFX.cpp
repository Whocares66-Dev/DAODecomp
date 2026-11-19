// Candidate for 0x00A67830 AnimBaseVFX::AnimBaseVFX. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimBase {
public:
    AnimBase();
    virtual ~AnimBase();  // slot 0 (+0x0)
    int pad0[3];
    unsigned char flags;  // +0x10
};

class AnimBaseVFX : public AnimBase {
public:
    AnimBaseVFX();
    virtual ~AnimBaseVFX();  // override: slot 0 (+0x0)
};

// FUNCTION: 0x00A67830
AnimBaseVFX::AnimBaseVFX()
{
    flags = 0x10;
}
