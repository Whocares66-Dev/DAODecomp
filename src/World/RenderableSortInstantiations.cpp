#include "PCH/WorldPCH.h"
#include "Renderer/RenderContext.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Renderer/SubmissionQueue.h"
#include "Renderer/TransformDistanceLess.h"
#include "Renderer/NodePositionDistanceLess.h"
#include "Math/Vector4f.h"
#include <algorithm>
#include "CCArea.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include <stdlib.h>
#include "World.h"
#include <math.h>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Physics/IPhysicsScene.h"
#include "Math/Sphere.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

template <class T> template <class Pred> void ECBase::ECDynArray<T>::Sort(const Pred &pred)
{
    std::sort(this->begin(), this->end(), pred);
}

// FUNCTION: 0x0045C5E0 ECBase::ECDynArray::Sort
template __declspec(noinline) void ECBase::ECDynArray<Graphics::IRenderableNode *>::Sort<
    Renderer::NodePositionDistanceLess>(const Renderer::NodePositionDistanceLess &);
// FUNCTION: 0x0045C650 ECBase::ECDynArray::Sort
template __declspec(noinline) void ECBase::ECDynArray<Graphics::IRenderableNode *>::Sort<
    Renderer::TransformDistanceLess>(const Renderer::TransformDistanceLess &);

template __declspec(noinline) bool std::vector<Graphics::IRenderableNode *>::empty() const;

namespace Renderer
{
extern SubmissionQueue *g_umbraSubmissionQueue;
}

extern Eclipse::IGraphicsInternal *g_graphics;
extern Renderer::RenderContext g_viewState;

extern const bool DAT_00B59409;

extern "C" void __cdecl _invalid_parameter_noinfo();

__forceinline void PositionXYZ(Vector3 &out, const Math::CollisionOutputParameter &hit)
{
    out.x = hit.volatilePointX;
    out.y = hit.volatilePointY;
    out.z = hit.volatilePointZ;
}

__forceinline unsigned int HitsSize(const ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                    bool &missingStorage)
{
    if (hits.RawFirst())
    {
        missingStorage = false;
        return (unsigned int)(hits.RawLast() - hits.RawFirst());
    }
    missingStorage = true;
    return 0;
}

__forceinline void Add(__m128 *out, const __m128 *__restrict position, const __m128 *__restrict offset)
{
    *out = _mm_add_ps(*position, *offset);
}

extern Math::CollisionOutputParameter g_collisionOutputParameter;
