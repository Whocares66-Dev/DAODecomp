// Candidate for 0x00A55D40 GraphicsStructures::CSpeedTreeWind::SetGustDurationMinMax. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    char pad0[0x18];
    float gustDurationMin;
    float gustDurationMax;
    void SetGustDurationMinMax(float minDuration, float maxDuration);
};
}

// FUNCTION: 0x00A55D40
void GraphicsStructures::CSpeedTreeWind::SetGustDurationMinMax(float minDuration, float maxDuration)
{
    gustDurationMin = minDuration;
    gustDurationMax = maxDuration;
}
