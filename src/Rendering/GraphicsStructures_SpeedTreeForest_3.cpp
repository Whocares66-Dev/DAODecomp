#include "Math/AABB.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeForest.h"

extern unsigned char g_captureMovie;
extern Math::Vector4f g_speedTreeCameraPosition;

namespace GraphicsStructures {
}
namespace GraphicsStructures {

}

extern unsigned char g_inUmbraDepthPass;
extern unsigned char g_depthPassColorWrite;
extern unsigned char g_shadowPartitionActive;

namespace GraphicsStructures {
}
namespace GraphicsStructures {

}

extern int g_cameraMovedFlag;
__declspec(noinline) void GraphicsStructures::SpeedTreeForest::UpdateCameraMoved()
{
    g_cameraMovedFlag = 1;
}

// From src/Rendering/0x00533360_GraphicsStructures_SpeedTreeForest_TryDrawStaticBillboards.cpp
// FUNCTION: 0x00533360
bool GraphicsStructures::SpeedTreeForest::TryDrawStaticBillboards(void* context)
{
    if (g_captureMovie != 0 || this->drawDisabled != 0)
        return false;
    if (this->allBillboards == 0) {
        float d = this->cameraBounds_4A0.DistanceSquared(&g_speedTreeCameraPosition);
        this->SetStaticBillboards(d > 0.0f);
        if (this->allBillboards == 0 && !this->unk34)
            return false;
    }
    this->DrawBillboards(context, false);
    return true;
}

// From src/Rendering/0x005370D0_GraphicsStructures_SpeedTreeForest_Render.cpp
// FUNCTION: 0x005370D0
void GraphicsStructures::SpeedTreeForest::Render(void* renderContext)
{
    if (g_inUmbraDepthPass == 0 ||
        (g_depthPassColorWrite != 0 && this->allBillboards == 0)) {
        if (!this->TryDrawStaticBillboards(renderContext)) {
            this->UpdateCameraMoved();
            this->UpdateLods();
            this->UpdateVisibility();
            if ((this->drawFlags & 4) != 0 && g_shadowPartitionActive == 0)
                this->DrawModels(renderContext);
        }
    }
}
