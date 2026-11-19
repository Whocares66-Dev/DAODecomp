// Candidate for 0x00537D60 Graphics::ISceneInstance::GetPhysicsScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x33];
    void* physicsScene;
    void* GetPhysicsScene(int unused);
};
}

// FUNCTION: 0x00537D60
void* Graphics::ISceneInstance::GetPhysicsScene(int unused)
{
    return physicsScene;
}
