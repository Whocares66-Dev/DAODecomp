// Candidate for 0x005313C0 GraphicsStructures::SpeedTreeInstance::SetDrawDistance. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[0x40];
    short pad1[8];
    short pad2[3];
    unsigned char drawDistanceStep;
    void SetDrawDistance(unsigned char step);
    void SetLodDistances();
};
}

// FUNCTION: 0x005313C0
void GraphicsStructures::SpeedTreeInstance::SetDrawDistance(unsigned char step)
{
    drawDistanceStep = step;
    SetLodDistances();
}
