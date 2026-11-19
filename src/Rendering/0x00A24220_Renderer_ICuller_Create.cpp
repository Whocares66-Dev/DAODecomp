#include <new>

void* __cdecl operator_new(unsigned int size);

namespace Renderer {

class IGenericMeshFrustumCuller {
public:
    IGenericMeshFrustumCuller(int kind);
    int pad[0x290 / 4];
};

class CShadowCasterCuller {
public:
    CShadowCasterCuller();
    int pad[0x2c0 / 4];
};

class ICuller {
public:
    static void* Create(int kind);
};

}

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
