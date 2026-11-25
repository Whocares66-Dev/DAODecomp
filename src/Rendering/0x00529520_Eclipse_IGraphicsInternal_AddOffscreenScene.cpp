// Candidate for 0x00529520 Eclipse::IGraphicsInternal::AddOffscreenScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00529520
void Eclipse::IGraphicsInternal::AddOffscreenScene(Graphics::ISceneInstance* value)
{
    offscreenScenes.push_back(value);
}
