// Candidate for 0x004517F0 Renderer::ShadowMaps::Partition::Invalidate.

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    void Invalidate();

private:
    int pad0[0x678 / 4];
    bool previousBoundsValid;
};

}
}

// FUNCTION: 0x004517F0
void Renderer::ShadowMaps::Partition::Invalidate()
{
    previousBoundsValid = false;
}
