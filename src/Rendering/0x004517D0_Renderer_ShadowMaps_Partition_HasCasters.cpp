// Candidate for 0x004517D0 Renderer::ShadowMaps::Partition::HasCasters. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    bool HasCasters() const;

private:
    int pad0[0x67C / 4];
    unsigned int casterCount;
};

}
}

// FUNCTION: 0x004517D0
bool Renderer::ShadowMaps::Partition::HasCasters() const
{
    return casterCount > 0 ? true : false;
}
