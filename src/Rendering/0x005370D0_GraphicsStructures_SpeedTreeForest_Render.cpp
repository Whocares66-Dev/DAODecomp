extern unsigned char g_inUmbraDepthPass;
extern unsigned char g_depthPassColorWrite;
extern unsigned char g_shadowPartitionActive;

namespace GraphicsStructures {
}
#include "GraphicsStructures/SpeedTreeForest.h"
namespace GraphicsStructures {

}

extern int g_cameraMovedFlag;
__declspec(noinline) void GraphicsStructures::SpeedTreeForest::UpdateCameraMoved()
{
    g_cameraMovedFlag = 1;
}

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
