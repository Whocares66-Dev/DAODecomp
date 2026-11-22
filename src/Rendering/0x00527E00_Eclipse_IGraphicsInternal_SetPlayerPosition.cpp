// Candidate for 0x00527E00 Eclipse::IGraphicsInternal::SetPlayerPosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

namespace Eclipse {
class IGraphicsInternal {
public:
    int pad0[0x58 / 4];
    Graphics::ISceneInstance* sceneInstance;
    void SetPlayerPosition(const Math::Vector4f* position);
};
}

// FUNCTION: 0x00527E00
void Eclipse::IGraphicsInternal::SetPlayerPosition(const Math::Vector4f* position)
{
    sceneInstance->SetPlayerPosition(position);
}
