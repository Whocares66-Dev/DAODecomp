// Candidate for 0x0067A2D0 KDCreatureBranch::GetSplit. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class KDCreatureBranch {
public:
    int pad0[3];
    float split;
    int axis;
    void GetSplit(int* outAxis, float* outSplit) const;
};

// FUNCTION: 0x0067A2D0
void KDCreatureBranch::GetSplit(int* outAxis, float* outSplit) const {
    *outAxis = axis;
    *outSplit = split;
}
