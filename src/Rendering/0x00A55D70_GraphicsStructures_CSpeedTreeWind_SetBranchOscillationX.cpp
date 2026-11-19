// Candidate for 0x00A55D70 GraphicsStructures::CSpeedTreeWind::SetBranchOscillationX.

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    char pad0[0xC];
    float limit;
    char pad1[0x50 - 0x10];
    float branchOscillationX[4];
    void SetBranchOscillationX(float a, float b, float c, float d);
};
}

// FUNCTION: 0x00A55D70
void GraphicsStructures::CSpeedTreeWind::SetBranchOscillationX(float a, float b, float c, float d)
{
    branchOscillationX[0] = a;
    branchOscillationX[1] = b;
    branchOscillationX[2] = c;
    branchOscillationX[3] = d;
}
