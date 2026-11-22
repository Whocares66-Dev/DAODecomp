#include "Renderer/LightManagerDefault.h"
#include "Math/VectorUA4f.h"
#include "Graphics/ISceneInstance.h"

namespace Renderer {
class ICameraInternal;
namespace ShadowMaps {
extern int s_flags;
extern unsigned int s_frameStamp;
extern int s_activePartitionCount;
extern int s_partitions;



extern float DAT_00bf20f4;
extern float DAT_00bf20f8;

void __cdecl SetEnabled(unsigned char enabled);
void __cdecl SetCamera(ICameraInternal* camera);
void __cdecl SetLightDirection(float* direction);
void __cdecl ResetMatrices();
void __cdecl UpdateSplits(void* camera);
}
}

struct Dir {
    float x, y, z, w;
};

namespace SpeedTree {
void __cdecl SetLightDirection(float* param_1);
}

namespace Renderer {
namespace ShadowMaps {

// FUNCTION: 0x00453900
void __cdecl Update(Graphics::ISceneInstance* scene, ICameraInternal* camera)
{
    static float s_speedTreeLightSwitch;
    static volatile float s_speedTreeLightDirection;
    static volatile float s_blurWidth;
    if (s_flags & 0x10) {
        SetEnabled(1);
        s_flags = s_flags & 0xffffffef;
    }
    if (camera == 0 || !(s_flags & 1)) {
        if (s_flags & 2) {
            return;
        }
    }
    else if (s_flags & 2) {
        s_flags = s_flags | 4;
        if (s_frameStamp < 50000) {
            s_frameStamp = s_frameStamp + 1;
        } else {
            s_frameStamp = 0;
        }
        SetCamera(camera);
        Dir local_30;
        local_30.x = 0.0f;
        local_30.y = 0.0f;
        local_30.z = 0.0f;
        local_30.w = 1.0f;
        Graphics::ISceneInstance* scn = (Graphics::ISceneInstance*)scene;
        Renderer::LightManagerDefault* mgr = (Renderer::LightManagerDefault*)scn->GetManager(1);
        if (mgr == 0 || !mgr->GetShadowDirection(&local_30.x)) {
            local_30.x = 0.0f;
            local_30.y = 0.0f;
            local_30.z = -1.0f;
            local_30.w = 0.0f;
        }
        float zero = 0.0f;
        if (s_speedTreeLightSwitch > zero) {
            local_30.x = s_speedTreeLightDirection;
            local_30.y = DAT_00bf20f4;
            local_30.z = DAT_00bf20f8;
            local_30.w = 0.0f;
            __declspec(align(16)) Math::VectorUA4f local_20(-local_30.x, -local_30.y, -local_30.z, 1.0f);
            SpeedTree::SetLightDirection(&local_20.x);
        }
        SetLightDirection(&local_30.x);
        UpdateSplits(camera);
        ResetMatrices();
        unsigned int i = 0;
        if ((unsigned int)s_activePartitionCount <= 0u) {
            return;
        }
        int* piVar3 = (int*)(s_partitions + 0x6c4);
        do {
            int iVar1 = piVar3[1];
            int first = *(volatile int*)piVar3;
            *(float*)(first + 0x10) = s_blurWidth;
            i = i + 1;
            *(float*)(iVar1 + 0x10) = s_blurWidth;
            piVar3 = (int*)((char*)piVar3 + 0x6d0);
        } while (i < (unsigned int)s_activePartitionCount);
        return;
    }
    if (s_flags & 4) {
        ResetMatrices();
        s_flags = s_flags & 0xfffffffb;
    }
}

}
}
