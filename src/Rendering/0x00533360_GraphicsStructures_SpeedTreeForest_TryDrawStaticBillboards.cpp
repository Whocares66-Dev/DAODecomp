#include "Math/AABB.h"  // verified class header (tools/adopt.py)
extern unsigned char g_captureMovie;
extern Math::Vector4f g_speedTreeCameraPosition;

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    bool TryDrawStaticBillboards(void* context);
    void DrawBillboards(void* context, bool perFrame);
    void SetStaticBillboards(bool enable);
    char pad0[0x2d];
    unsigned char allBillboards;
    unsigned char drawDisabled;
    char pad1[0x34 - 0x2f];
    bool unk34;
    char pad2[0x4a0 - 0x35];
    Math::AABB cameraBounds;
};
}

// FUNCTION: 0x00533360
bool GraphicsStructures::SpeedTreeForest::TryDrawStaticBillboards(void* context)
{
    if (g_captureMovie != 0 || this->drawDisabled != 0)
        return false;
    if (this->allBillboards == 0) {
        float d = this->cameraBounds.DistanceSquared(&g_speedTreeCameraPosition);
        this->SetStaticBillboards(d > 0.0f);
        if (this->allBillboards == 0 && !this->unk34)
            return false;
    }
    this->DrawBillboards(context, false);
    return true;
}
