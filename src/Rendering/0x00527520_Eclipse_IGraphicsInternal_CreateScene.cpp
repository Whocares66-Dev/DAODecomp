// Candidate for 0x00527520 Eclipse::IGraphicsInternal::CreateScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Graphics {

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
