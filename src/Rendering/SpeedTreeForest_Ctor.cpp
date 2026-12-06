#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeWorld.h"
#include "Math/Matrix4x4f.h"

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

// folded in the exe with Stub::GetDword_0x8 (0x007B51E0)
Graphics::IWindInstance *GraphicsStructures::SpeedTreeWorld::WindProxy::GetWindInstance()
{
    return static_cast<Graphics::IWindInstance *>(wind);
}
