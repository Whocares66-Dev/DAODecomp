// Candidate for 0x0052AEA0 Eclipse::IGraphicsInternal::SetSceneTime. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x48];
    double unk48;
    void SetSceneTime(double time);
};
}

// FUNCTION: 0x0052AEA0
void Eclipse::IGraphicsInternal::SetSceneTime(double time)
{
    unk48 = time;
}
