namespace Graphics {
class MaterialObjectInstance {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void DrawWith(void* mesh, void* view, int flag);
};
}

namespace Renderer {
void* __cdecl GetViewState();
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x005277E0
void Eclipse::IGraphicsInternal::DrawVignette()
{
    vignetteMaterial->DrawWith(vignetteMesh, Renderer::GetViewState(), 1);
}
