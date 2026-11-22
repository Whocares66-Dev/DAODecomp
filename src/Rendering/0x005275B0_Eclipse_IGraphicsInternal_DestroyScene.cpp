// Candidate for 0x005275B0 Eclipse::IGraphicsInternal::DestroyScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void DestroyScene(Graphics::ISceneInstance * scene);
};
}

// FUNCTION: 0x005275B0
void Eclipse::IGraphicsInternal::DestroyScene(Graphics::ISceneInstance * scene)
{
    Graphics::ISceneInstance::Destroy(scene);
}
