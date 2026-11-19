// Candidate for 0x00528050 Eclipse::IGraphicsInternal::SetFrameEffectsEnabled. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern bool g_frameEffectsEnabled;

namespace Eclipse {
class IGraphicsInternal {
public:
    void SetFrameEffectsEnabled(bool enabled);
};
}

// FUNCTION: 0x00528050
void Eclipse::IGraphicsInternal::SetFrameEffectsEnabled(bool enabled)
{
    g_frameEffectsEnabled = enabled;
}
