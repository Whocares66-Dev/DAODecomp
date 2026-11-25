// Candidate for 0x00527E00 Eclipse::IGraphicsInternal::SetPlayerPosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527E00
void Eclipse::IGraphicsInternal::SetPlayerPosition(const Math::Vector4f* position)
{
    scene58->SetPlayerPosition(position);
}
