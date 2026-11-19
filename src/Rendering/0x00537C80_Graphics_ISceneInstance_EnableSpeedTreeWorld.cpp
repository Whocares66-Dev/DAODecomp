namespace GraphicsStructures {
class SpeedTreeWorld {
public:
    SpeedTreeWorld();
    virtual ~SpeedTreeWorld();
    virtual void vfunc1();
    virtual void vfunc2();
    int pad0[6];
};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x20];
    GraphicsStructures::SpeedTreeWorld* speedTreeWorld;   // +0x80
    void EnableSpeedTreeWorld(bool enable);
};
}

// FUNCTION: 0x00537C80
void Graphics::ISceneInstance::EnableSpeedTreeWorld(bool enable)
{
    if (enable) {
        if (speedTreeWorld == 0) {
            speedTreeWorld = new GraphicsStructures::SpeedTreeWorld();
        }
    } else {
        if (speedTreeWorld != 0) {
            delete speedTreeWorld;
            speedTreeWorld = 0;
        }
    }
}
