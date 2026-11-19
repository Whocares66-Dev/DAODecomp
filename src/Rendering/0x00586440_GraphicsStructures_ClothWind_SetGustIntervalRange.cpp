// Candidate for 0x00586440 GraphicsStructures::ClothWind::SetGustIntervalRange. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ClothWind {
public:
    int pad0[0xB];
    float gustIntervalMin;
    float gustIntervalMax;
    void SetGustIntervalRange(float minimum, float maximum);
};
}

// FUNCTION: 0x00586440
void GraphicsStructures::ClothWind::SetGustIntervalRange(float minimum, float maximum)
{
    gustIntervalMin = minimum;
    gustIntervalMax = maximum;
}
