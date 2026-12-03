#include "Renderer/NodePositionDistanceLess.h"
#include "Graphics/IRenderableNode.h"

namespace Renderer
{
__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
};
} // namespace Renderer

// From src/Rendering/0x0045B0F0_Renderer_NodePositionDistanceLess_operator.cpp
namespace Renderer
{
// FUNCTION: 0x0045B0F0
bool NodePositionDistanceLess::operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b)
{
    Vec4 pb;
    Vec4 ref;
    Vec4 pa;
    ref.x = x;
    ref.y = y;
    ref.z = z;
    pa.x = 0.0f;
    pa.y = 0.0f;
    pa.z = 0.0f;
    pb.x = 0.0f;
    pb.y = 0.0f;
    pb.z = 0.0f;
    a->GetWorldTranslationXYZ(&pa.x);
    b->GetWorldTranslationXYZ(&pb.x);
    __m128 r = *(__m128 *)&ref;
    *(__m128 *)&ref = _mm_sub_ps(*(__m128 *)&pa, r);
    *(__m128 *)&pb = _mm_sub_ps(*(__m128 *)&pb, r);
    float dA = (ref.y * ref.y + ref.x * ref.x) + ref.z * ref.z;
    float dB = (pb.y * pb.y + pb.x * pb.x) + pb.z * pb.z;
    return dA > dB;
}

} // namespace Renderer
