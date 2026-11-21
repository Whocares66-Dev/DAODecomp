#include "../../include/Renderer/ICuller.h"

void* __cdecl operator_new(unsigned int size);

namespace Renderer {
class IGenericMeshFrustumCuller {
public:
    IGenericMeshFrustumCuller(int kind);
    int pad[0x290 / 4];
};
}

namespace Renderer {
class CShadowCasterCuller {
public:
    CShadowCasterCuller();
    int pad[0x2c0 / 4];
};
}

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
