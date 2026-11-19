namespace Umbra {
class Camera {
public:
    void setParameters(int a, int b, int c, float d, float e);
};
}

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    void SetUmbraCameraParameters(void* settings, void* desc);

private:
    int pad0[0x680 / 4];
    void* umbraCamera;
};

}
}

// FUNCTION: 0x00451790
void Renderer::ShadowMaps::Partition::SetUmbraCameraParameters(void* settings, void* desc)
{
    int size = *(int*)((char*)desc + 4);
    ((Umbra::Camera*)umbraCamera)->setParameters(size, size, 1, 1.0f, 1.0f);
}
