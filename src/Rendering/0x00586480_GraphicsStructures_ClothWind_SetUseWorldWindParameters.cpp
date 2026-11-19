// Candidate for 0x00586480 GraphicsStructures::ClothWind::SetUseWorldWindParameters. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ClothWind {
public:
    char pad0[0x50];
    bool useWorldWindParameters;
    void SetUseWorldWindParameters(bool enabled);
};
}

// FUNCTION: 0x00586480
void GraphicsStructures::ClothWind::SetUseWorldWindParameters(bool enabled)
{
    this->useWorldWindParameters = enabled;
}
