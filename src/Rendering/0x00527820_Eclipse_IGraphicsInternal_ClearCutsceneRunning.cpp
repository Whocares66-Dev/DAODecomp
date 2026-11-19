// Candidate for 0x00527820 Eclipse::IGraphicsInternal::ClearCutsceneRunning. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xC9];
    unsigned char unkC9;
    void ClearCutsceneRunning();
};
}

// FUNCTION: 0x00527820
void Eclipse::IGraphicsInternal::ClearCutsceneRunning()
{
    unkC9 = 0;
}
