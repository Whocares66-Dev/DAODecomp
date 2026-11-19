// Candidate for 0x00586460 GraphicsStructures::ClothWind::SetScaleStrengthByWorldWind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ClothWind {
public:
    char pad0[0x52];
    bool scaleStrengthByWorldWind;
    void SetScaleStrengthByWorldWind(bool enabled);
};
}

// FUNCTION: 0x00586460
void GraphicsStructures::ClothWind::SetScaleStrengthByWorldWind(bool enabled)
{
    scaleStrengthByWorldWind = enabled;
}
