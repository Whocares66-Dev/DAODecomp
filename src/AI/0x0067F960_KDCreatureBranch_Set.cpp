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
    void GetNodeMasks(unsigned int* out, void* node);
    void Set(void* param_1, void* param_2, int param_3, float param_4);
};

// FUNCTION: 0x0067F960
void KDCreatureBranch::Set(void* param_1, void* param_2, int param_3, float param_4)
{
    unsigned int a[8];
    unsigned int b[8];
    split = param_4;
    left = param_1;
    axis = param_3;
    right = param_2;
    GetNodeMasks(a, param_1);
    GetNodeMasks(b, param_2);
    unsigned int* p;
    p = roomMask + 4;
    *p = *p | a[4];
    p = roomMask + 5;
    *p = *p | a[5];
    p = roomMask + 6;
    *p = *p | a[6];
    p = roomMask + 7;
    *p = *p | a[7];
    roomMask[4] |= b[4];
    roomMask[5] |= b[5];
    roomMask[6] |= b[6];
    roomMask[7] |= b[7];
}
