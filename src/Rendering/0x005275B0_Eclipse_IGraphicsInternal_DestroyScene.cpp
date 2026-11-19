// Candidate for 0x005275B0 Eclipse::IGraphicsInternal::DestroyScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance {
public:
    static void Destroy(void * scene);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void DestroyScene(void * scene);
};
}

// FUNCTION: 0x005275B0
void Eclipse::IGraphicsInternal::DestroyScene(void * scene)
{
    Graphics::ISceneInstance::Destroy(scene);
}
