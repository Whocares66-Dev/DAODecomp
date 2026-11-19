// Candidate for 0x0067E3B0 KDCreatureBranch::KDCreatureBranch. Check: python tools/daocheck.py <this file>

class IKDNode {
public:
    virtual ~IKDNode();
    virtual void vf04();
};

class KDCreatureBranch : public IKDNode {
public:
    void* left;
    void* right;
    float split;
    int axis;
    int pad14;
    unsigned int roomMask[8];
    KDCreatureBranch();
    virtual ~KDCreatureBranch();
    virtual void vf04();
};

// FUNCTION: 0x0067E3B0
KDCreatureBranch::KDCreatureBranch() {
    split = 0.0f;
    left = 0;
    right = 0;
    axis = 0;
    roomMask[4] = 0;
    roomMask[5] = 0;
    roomMask[6] = 0;
    roomMask[7] = 0;
    roomMask[0] = 0;
    roomMask[1] = 0;
    roomMask[2] = 0;
    roomMask[3] = 0;
}
