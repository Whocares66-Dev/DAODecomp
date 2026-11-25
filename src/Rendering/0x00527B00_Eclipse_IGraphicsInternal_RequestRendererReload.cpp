// Candidate for 0x00527B00 Eclipse::IGraphicsInternal::RequestRendererReload. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527B00
void Eclipse::IGraphicsInternal::RequestRendererReload()
{
    rendererReloadRequested = true;
}
