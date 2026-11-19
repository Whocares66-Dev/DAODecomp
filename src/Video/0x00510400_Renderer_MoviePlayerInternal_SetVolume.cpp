// Candidate for 0x00510400 Renderer::MoviePlayerInternal::SetVolume. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class MoviePlayerInternal {
public:
    char pad0[0x50];
    int unk50;
    void SetVolume(int volume);
};
}

// FUNCTION: 0x00510400
void Renderer::MoviePlayerInternal::SetVolume(int volume)
{
    unk50 = volume;
}
