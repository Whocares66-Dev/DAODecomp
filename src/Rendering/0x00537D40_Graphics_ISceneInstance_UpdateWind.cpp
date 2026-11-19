namespace GraphicsStructures {
class SpeedTreeWorld {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x20];
    GraphicsStructures::SpeedTreeWorld* speedTreeWorld;   // +0x80
    void UpdateWind();
};
}

// FUNCTION: 0x00537D40
void Graphics::ISceneInstance::UpdateWind()
{
    if (speedTreeWorld != 0) {
        speedTreeWorld->vfunc2();
    }
}
