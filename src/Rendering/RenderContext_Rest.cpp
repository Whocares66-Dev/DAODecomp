#include "Renderer/RenderContext.h"
#include "Math/Matrix4x4f.h"

extern Renderer::RenderContext g_viewState;

namespace Renderer
{
// FUNCTION: 0x0045B000
void *__cdecl GetViewState()
{
    return &g_viewState;
}
} // namespace Renderer
