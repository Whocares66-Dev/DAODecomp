// Candidate for 0x00527520 Eclipse::IGraphicsInternal::CreateScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance {
public:
    static void * Create(bool value);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void * CreateScene();
};
}

// FUNCTION: 0x00527520
void * Eclipse::IGraphicsInternal::CreateScene()
{
    return Graphics::ISceneInstance::Create(false);
}
