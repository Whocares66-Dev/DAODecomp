// Candidate for 0x00586470 GraphicsStructures::ClothWind::SetUseWorldWindDirection. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ClothWind {
public:
    char pad0[0x51];
    bool useWorldWindDirection;
    void SetUseWorldWindDirection(bool enabled);
};
}

// FUNCTION: 0x00586470
void GraphicsStructures::ClothWind::SetUseWorldWindDirection(bool enabled)
{
    useWorldWindDirection = enabled;
}
