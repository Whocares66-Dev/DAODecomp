#include "dao_vc8_intrin.h"
#include <xmmintrin.h>
#include <math.h>
#include "SpeedTree.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Math/Matrix4x4f.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "Graphics/MaterialObjectManager.h"
#include "Renderer/VertexStreamList.h"
#include "String/String.h"
#include "GraphicsStructures/BillboardVertex.h"
#include "Math/VectorUA4f.h"

// The forest destructor inlines the array destructor and calls vector::_Tidy.
template __declspec(noinline) __declspec(nothrow) void std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup *>::_Tidy();
template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::~ECDynArray()
{
}

// The exe calls these out of line (empty 0x0086BEE0, folded across pointer
// element types).
template __declspec(noinline) bool std::vector<GraphicsStructures::SpeedTreeInstance *>::empty() const;

extern Eclipse::IGraphicsInternal *g_graphics;
extern float g_cutoffFade;

// Keep this expression at x87 precision until the result is passed to SetLod.
#define SPEEDTREE_LOD_MAX(value, low) ((value) > (low) ? (value) : (low))
#define SPEEDTREE_LOD_MIN(value, high) ((value) < (high) ? (value) : (high))
extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

namespace
{

__forceinline int GetLightKind(GraphicsStructures::ILight *light)
{
    typedef int(__thiscall * LightKind)(GraphicsStructures::ILight *);
    return (*reinterpret_cast<LightKind **>(light))[4](light);
}

template <class T> __forceinline T *GetData(ECBase::ECDynArray<T> &a)
{
    return a.size() ? &*a.begin() : 0;
}
} // namespace

// Out-of-line bodies of SpeedTreeInstance's accessors: Cull's register use
// relies on them being in this unit.
__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return unk8;
}
__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible)
    {
        flags |= 2;
        return;
    }
    flags &= ~2u;
}

Math::Vector4f g_speedTreeCameraPosition;
extern Renderer::ICameraInternal *g_speedTreeCamera;
unsigned char g_captureMovie;
extern bool g_inUmbraDepthPass;
extern unsigned char g_depthPassColorWrite;
extern bool g_shadowPartitionActive;

__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::WriteBillboardLod(void *vertices)
{
    float *v = static_cast<float *>(vertices);
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}

namespace GraphicsStructures
{


















#undef SPEEDTREE_LOD_MIN
#undef SPEEDTREE_LOD_MAX






} // namespace GraphicsStructures

static __forceinline void SetMin(Math::AABB &box, float v)
{
    box.min.x = v;
    box.min.y = v;
    box.min.z = v;
    box.UpdateCenter();
}
static __forceinline void SetMax(Math::AABB &box, float v)
{
    box.max.x = v;
    box.max.y = v;
    box.max.z = v;
    box.UpdateCenter();
}

// FUNCTION: 0x00535BB0
GraphicsStructures::SpeedTreeForest::SpeedTreeForest(const ECBase::ECString &n, bool plainForest)
    : isPlainForest(plainForest), allBillboards(false), drawDisabled(false), staticBillboardCount(0),
      staticBillboardsEnabled(false), modelGroups(0), drawFlags(0), lastGroup(0), cameraPos(0, 0, 0), culler(0),
      stamp350(0), billboardVertexStream(0), billboardIndexStream(0), sink(0), billboardVertexStride(0),
      billboardMaterial(0), billboardVertexDeclaration(0)
{
    SetMin(cameraBounds, 1000000.0f);
    SetMax(cameraBounds, -1000000.0f);
    SetMin(cameraBounds_4A0, 1000000.0f);
    SetMax(cameraBounds_4A0, -1000000.0f);
    name = n;
    matA = *static_cast<Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
    matB = *static_cast<Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
    Math::Vector4f zero(0, 0, 0);
    cameraPos.v = zero.v;
    culler = static_cast<Renderer::ICuller *>(Renderer::ICuller::Create(0));
}


namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles; // 0x00C31708
}
namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0
static __forceinline void *ParameterName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}


} // namespace GraphicsStructures



int GraphicsStructures::SpeedTreeForest::GetKind()
{
    return 11;
}
