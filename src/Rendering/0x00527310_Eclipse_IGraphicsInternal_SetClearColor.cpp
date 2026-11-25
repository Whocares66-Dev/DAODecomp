// Candidate for 0x00527310 Eclipse::IGraphicsInternal::SetClearColor.

namespace Renderer {
class Renderer {
public:
    void SetClearColor(float* rgba);
};
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527310
void Eclipse::IGraphicsInternal::SetClearColor(float* rgba)
{
    if (renderer != 0)
        renderer->SetClearColor(rgba);
}
