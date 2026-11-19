// Candidate for 0x00527530 Eclipse::IGraphicsInternal::CreateSceneCamera.

namespace GraphicsStructures {
class SceneCamera {
public:
    int pad0[0x10];
    SceneCamera(void* name, bool flag, int value);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void* CreateSceneCamera(void* name);
};
}

// FUNCTION: 0x00527530
void* Eclipse::IGraphicsInternal::CreateSceneCamera(void* name)
{
    return new GraphicsStructures::SceneCamera(name, false, 0);
}
