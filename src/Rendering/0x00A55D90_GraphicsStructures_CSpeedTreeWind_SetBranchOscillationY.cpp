// Candidate for 0x00A55D90 GraphicsStructures::CSpeedTreeWind::SetBranchOscillationY.

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    char pad0[0x60];
    float branchOscillationY[4];
    void SetBranchOscillationY(float a, float b, float c, float d);
};
}

// FUNCTION: 0x00A55D90
void GraphicsStructures::CSpeedTreeWind::SetBranchOscillationY(float a, float b, float c, float d)
{
    branchOscillationY[0] = a;
    branchOscillationY[1] = b;
    branchOscillationY[2] = c;
    branchOscillationY[3] = d;
}
