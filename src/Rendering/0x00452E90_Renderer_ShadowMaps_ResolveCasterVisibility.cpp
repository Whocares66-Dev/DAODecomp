#include "Umbra/Camera.h"
#include "Renderer/ShadowMaps/Partition.h"
#include <windows.h>



namespace Renderer {
namespace ShadowMaps {


struct Commander {
    int pad0[2];
    void* unk8;
    int unkC;
};

extern int s_frameStamp;

__declspec(noinline) void __cdecl GetFrameStamp(int* out)
{
    *out = 0;
    out[1] = s_frameStamp;
}

void __cdecl ResolveCasterVisibility(void* partition);

}
}

extern Renderer::ShadowMaps::Commander* g_pIPartitionUmbraCommander;

// FUNCTION: 0x00452E90
void __cdecl Renderer::ShadowMaps::ResolveCasterVisibility(void* partition)
{
    if (g_pIPartitionUmbraCommander) {
        if (partition) {
            Umbra::Camera* cam = (Umbra::Camera *)(((Partition*)partition)->umbraCamera);
            if (cam) {
                GetFrameStamp((int*)&g_pIPartitionUmbraCommander->unkC);
                g_pIPartitionUmbraCommander->unk8 = partition;
                g_pIPartitionUmbraCommander->unkC = ((Partition*)partition)->unk670;
                cam->resolveVisibility((Umbra::Commander *)(g_pIPartitionUmbraCommander), 1, 0.0f);
            }
        }
    }
}
