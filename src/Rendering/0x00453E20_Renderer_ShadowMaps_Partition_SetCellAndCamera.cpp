namespace Core {
template<class T> struct Vec {
    void VectorClear(int);
};
}

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    void SetCell(void* cell);
    unsigned char SetUpLightCamera(void* arg);
    bool SetCellAndCamera(void* cell, void* camera);

private:
    int pad0[0x6B4 / 4];
    Core::Vec<void*> invisibleCasters;
};

}
}

// FUNCTION: 0x00453E20
bool Renderer::ShadowMaps::Partition::SetCellAndCamera(void* cell, void* camera)
{
    SetCell(camera);
    invisibleCasters.VectorClear(0);
    SetUpLightCamera(cell);
    return true;
}
