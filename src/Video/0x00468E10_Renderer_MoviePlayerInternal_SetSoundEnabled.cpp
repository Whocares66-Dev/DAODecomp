// Candidate for 0x00468E10 Renderer::MoviePlayerInternal::SetSoundEnabled. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class MoviePlayerInternal {
public:
    char pad0[0x54];
    bool soundEnabled;
    void SetSoundEnabled(bool enabled);
};
}

// FUNCTION: 0x00468E10
void Renderer::MoviePlayerInternal::SetSoundEnabled(bool enabled)
{
    soundEnabled = enabled;
}
