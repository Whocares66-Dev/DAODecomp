#include "Renderer/RenderContext.h"
#include "Math/Matrix4x4f.h"

namespace Stub
{
void __cdecl NoOp();
}

namespace Stub
{
namespace Vector4One
{
extern Math::Float4 s_vector;
}
} // namespace Stub

namespace Stub
{
namespace Vector4One
{
extern int s_guard;
}
} // namespace Stub

extern Renderer::RenderContext g_viewState;

namespace Renderer
{
// FUNCTION: 0x0045B000
void *__cdecl GetViewState()
{
    return &g_viewState;
}
} // namespace Renderer
