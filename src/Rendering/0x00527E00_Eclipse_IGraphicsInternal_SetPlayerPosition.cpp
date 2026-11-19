// Candidate for 0x00527E00 Eclipse::IGraphicsInternal::SetPlayerPosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance {
public:
    void SetPlayerPosition(void* position);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    int pad0[0x58 / 4];
    Graphics::ISceneInstance* sceneInstance;
    void SetPlayerPosition(void* position);
};
}

// FUNCTION: 0x00527E00
void Eclipse::IGraphicsInternal::SetPlayerPosition(void* position)
{
    sceneInstance->SetPlayerPosition(position);
}
