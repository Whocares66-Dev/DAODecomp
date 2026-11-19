// Candidate for 0x00527810 Eclipse::IGraphicsInternal::SetCutsceneRunning. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xC9];
    unsigned char unkC9;
    void SetCutsceneRunning();
};
}

// FUNCTION: 0x00527810
void Eclipse::IGraphicsInternal::SetCutsceneRunning()
{
    unkC9 = 1;
}
