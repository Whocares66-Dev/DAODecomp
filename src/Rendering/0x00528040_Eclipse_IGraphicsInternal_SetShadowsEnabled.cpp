// Candidate for 0x00528040 Eclipse::IGraphicsInternal::SetShadowsEnabled. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
namespace ShadowMaps {
void SetEnabled(bool enabled);
}
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00528040
void Eclipse::IGraphicsInternal::SetShadowsEnabled(bool enabled)
{
    Renderer::ShadowMaps::SetEnabled(enabled);
}
