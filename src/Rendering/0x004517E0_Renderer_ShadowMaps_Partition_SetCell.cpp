// Candidate for 0x004517E0 Renderer::ShadowMaps::Partition::SetCell. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Umbra {
class Camera {
public:
    void setCell(void* cell);
};
}

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    void SetCell(void* cell);

private:
    int pad0[0x680 / 4];
    void* umbraCamera;
};

}
}

// FUNCTION: 0x004517E0
void Renderer::ShadowMaps::Partition::SetCell(void* cell)
{
    ((Umbra::Camera*)umbraCamera)->setCell(cell);
}

