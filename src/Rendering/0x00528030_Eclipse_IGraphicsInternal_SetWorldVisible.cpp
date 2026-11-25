// Candidate for 0x00528030 Eclipse::IGraphicsInternal::SetWorldVisible. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00528030
void Eclipse::IGraphicsInternal::SetWorldVisible(bool visible)
{
    s_worldVisible = visible;
}
