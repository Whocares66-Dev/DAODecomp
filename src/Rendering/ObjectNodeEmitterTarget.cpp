// The original translation unit of the object 0x005B0B80..0x005B0CB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/Dependency.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"
#include <new>
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/Batch.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/VertexElement.h"
#include "Graphics/MaterialObjectManager.h"
#include "Math/Vector3f.h"
#include "Renderer/VertexStreamList.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Animation/AnimationManager.h"
#include <math.h>
#include <string.h>

// FUNCTION: 0x005B0B80
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterTargetBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *blueprint, int *readerWord)
{
    ObjectNodeEmitterTarget *node =
        static_cast<ObjectNodeEmitterTarget *>(ObjectNodeEmitterTarget::Create(*cursor, owner, this));
    *cursor += sizeof(*node);
    InitNode(owner, auxiliary, node, readerWord);
    node->instantiated = true;
    owner->SetForceUpdate(true);
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ObjectNode *child =
            (*children.GetOrDefault(i))->Instantiate(cursor, auxiliary, owner, target, blueprint, readerWord);
        if (child != 0)
            node->AddChild(child);
    }
    return node;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
void GraphicsStructures::ObjectNodeEmitterTarget::GetMemoryFootprint(int *a, int *b)
{
    int *pa = a;
    int *pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNode::GetMemoryFootprint((int *)&a, (int *)&b);
    *pa += (int)a;
    *pb += (int)b;
}

} // namespace GraphicsStructures
// the exe folds this trivial body with bytes b812000000c3 (0x009C89F0)
int GraphicsStructures::ObjectNodeEmitterTarget::GetKind()
{
    return 18;
}

// FUNCTION: 0x005B0C60
unsigned GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetNodeSize()
{
    return 480;
}

namespace GraphicsStructures
{
// FUNCTION: 0x005B0C70
void ObjectNodeWeapontrail::RenderPasses(void *context, void *pass, void *index)
{
    if (enabled || fading)
    {
        materialInstance->RenderPasses(GetDrawBatch(), context, 1, static_cast<Graphics::MaterialPass *>(pass),
                                       reinterpret_cast<unsigned int>(index));
    }
}

} // namespace GraphicsStructures

namespace
{

// Builds the trail's vertex streams and draw batch and registers the node for
// rendering. Kept as an inline helper: inside it `node` is a parameter, so the
// compiler knows it cannot point at the local declaration array, which decides
// the instruction order before the segment allocation.

} // namespace

namespace Math
{
float __cdecl FastSqrt(float x);

}

// Same-TU visibility lets VC8 see that interpolation leaves the endpoints intact.
inline __declspec(noinline) float *__cdecl Vector3::Lerp(float *out, float *a, float *b, float t)
{
    __declspec(align(16)) float s1[4];
    __declspec(align(16)) float s2[4];
    s1[0] = b[0] * t;
    s1[1] = b[1] * t;
    s1[2] = b[2] * t;
    float omt = 1.0f - t;
    s2[0] = a[0] * omt;
    s2[1] = a[1] * omt;
    s2[2] = a[2] * omt;
    __m128 r = _mm_add_ps(_mm_load_ps(s2), _mm_load_ps(s1));
    _mm_store_ps(out, r);
    return out;
}

namespace
{
using Math::Vector4f;

} // namespace
