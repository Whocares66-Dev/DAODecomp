#include "../../include/Renderer/ICuller.h"

// The derived headers still carry independent reconstructions of ICuller.
// Keep those names distinct while sharing the canonical Math::AABB.
#define ICuller MeshFrustumCullerBase
#include "Renderer/IGenericMeshFrustumCuller.h"
#undef ICuller

#define ICuller ShadowCasterCullerBase
#define IGenericMeshFrustumCuller ShadowCasterFrustumBase
#define Vec4f ShadowCasterVec4f
#include "Renderer/CShadowCasterCuller.h"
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



inline Math::CollisionObject::~CollisionObject() {}
