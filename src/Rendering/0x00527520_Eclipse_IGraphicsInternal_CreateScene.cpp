// Candidate for 0x00527520 Eclipse::IGraphicsInternal::CreateScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527520
Graphics::ISceneInstance* Eclipse::IGraphicsInternal::CreateScene()
{
    return Graphics::ISceneInstance::Create(false);
}
