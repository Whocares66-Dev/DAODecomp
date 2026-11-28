#include "Renderer/ICuller.h"
#include "Renderer/IGenericMeshFrustumCuller.h"
#include "Renderer/CShadowCasterCuller.h"

// ~ICuller 0x00A23F90 is inline: its out-of-line copy is emitted by
// IGenericMeshFrustumCuller.cpp.

// From src/Rendering/0x00A24220_Renderer_ICuller_Create.cpp
// FUNCTION: 0x00A24220
void *__cdecl Renderer::ICuller::Create(int kind)
{
    if (kind == 0)
    {
        return new Renderer::IGenericMeshFrustumCuller(0);
    }
    else if (kind == 1)
    {
        return new Renderer::CShadowCasterCuller();
    }
    return 0;
}
