namespace Math {
struct AABB {
    float DistanceSquared(const float* point);
    int pad0[0x140 / 4];
};
}

extern unsigned char g_captureMovie;
extern float g_speedTreeCameraPosition[3];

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
        float d = this->cameraBounds.DistanceSquared(g_speedTreeCameraPosition);
        this->SetStaticBillboards(d > 0.0f);
        if (this->allBillboards == 0 && !this->unk34)
            return false;
    }
    this->DrawBillboards(context, false);
    return true;
}
