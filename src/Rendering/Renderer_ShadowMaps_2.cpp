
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

namespace Renderer {
namespace ShadowMaps {

extern unsigned int s_flags;

// From src/Rendering/0x004517E0_Renderer_ShadowMaps_Partition_SetCell.cpp
// FUNCTION: 0x004517E0
void Renderer::ShadowMaps::Partition::SetCell(void* cell)
{
    ((Umbra::Camera*)umbraCamera)->setCell(cell);
}

// From src/Rendering/0x00451800_Renderer_ShadowMaps_SetEnabled.cpp
// FUNCTION: 0x00451800
void __cdecl SetEnabled(unsigned char enabled)
{
    if (enabled != 0) {
        s_flags = s_flags | 2;
        return;
    }
    s_flags = s_flags & 0xfffffffd;
    return;
}

}
}
