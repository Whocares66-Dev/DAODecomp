// Candidate for 0x00A55E00 GraphicsStructures::CSpeedTreeWind::GetGustDurationMinMax. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    char pad0[0x18];
    float gustDurationMin;
    float gustDurationMax;
    void GetGustDurationMinMax(float* minDuration, float* maxDuration);
};
}

// FUNCTION: 0x00A55E00
void GraphicsStructures::CSpeedTreeWind::GetGustDurationMinMax(float* minDuration, float* maxDuration)
{
    *minDuration = gustDurationMin;
    *maxDuration = gustDurationMax;
}
