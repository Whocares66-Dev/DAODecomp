#include "../../include/Renderer/ICuller.h"

// Each derived-class header carries its own reconstruction of the base types.
// Keep those names distinct while retaining the concrete constructor names.
#define ICuller MeshFrustumCullerBase
#define AABB MeshFrustumAABB
#define CollisionObject MeshFrustumCollisionObject
#include "Renderer/IGenericMeshFrustumCuller.h"
#undef CollisionObject
#undef AABB
#undef ICuller

#define ICuller ShadowCasterCullerBase
#define IGenericMeshFrustumCuller ShadowCasterFrustumBase
#define Vec4f ShadowCasterVec4f
#define AABB ShadowCasterAABB
#define CollisionObject ShadowCasterCollisionObject
#include "Renderer/CShadowCasterCuller.h"
#undef CollisionObject
#undef AABB
#undef Vec4f
#undef IGenericMeshFrustumCuller
#undef ICuller

// From src/Rendering/0x00A23F90_Renderer_ICuller_ICuller.cpp
// FUNCTION: 0x00A23F90
Renderer::ICuller::~ICuller() {}

// From src/Rendering/0x00A24220_Renderer_ICuller_Create.cpp
// FUNCTION: 0x00A24220
void* __cdecl Renderer::ICuller::Create(int kind)
{
    if (kind == 0) {
        return new Renderer::IGenericMeshFrustumCuller(0);
    }
    else if (kind == 1) {
        return new Renderer::CShadowCasterCuller();
    }
    return 0;
}


