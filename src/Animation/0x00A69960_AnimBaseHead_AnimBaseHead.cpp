// Candidate for 0x00A69960 AnimBaseHead::AnimBaseHead. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimBase {
public:
    virtual ~AnimBase();
    int pad0[3];
    unsigned char flags;  // +0x10
};

class AnimBaseWield : public AnimBase {
public:
    AnimBaseWield();
    virtual ~AnimBaseWield();
};

class AnimBaseHead : public AnimBaseWield {
public:
    AnimBaseHead();
    virtual ~AnimBaseHead();
};

// FUNCTION: 0x00A69960
AnimBaseHead::AnimBaseHead() {
    flags |= 4;
}
