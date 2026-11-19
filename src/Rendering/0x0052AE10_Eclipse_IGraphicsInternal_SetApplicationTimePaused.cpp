// Candidate for 0x0052AE10 Eclipse::IGraphicsInternal::SetApplicationTimePaused. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class IGraphicsInternal {
public:
    int pad0[0x32];
    short pad1;
    bool applicationTimePaused;
    void SetApplicationTimePaused(bool paused);
};
}

// FUNCTION: 0x0052AE10
void Eclipse::IGraphicsInternal::SetApplicationTimePaused(bool paused)
{
    applicationTimePaused = paused;
}
