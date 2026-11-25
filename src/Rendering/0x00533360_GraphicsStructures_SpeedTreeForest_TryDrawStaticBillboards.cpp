#include "Math/AABB.h"  // verified class header (tools/adopt.py)
extern unsigned char g_captureMovie;
extern Math::Vector4f g_speedTreeCameraPosition;

namespace GraphicsStructures {
}
#include "GraphicsStructures/SpeedTreeForest.h"
namespace GraphicsStructures {

}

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
