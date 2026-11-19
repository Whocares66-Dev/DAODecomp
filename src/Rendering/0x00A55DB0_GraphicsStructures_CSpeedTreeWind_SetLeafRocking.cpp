// Candidate for 0x00A55DB0 GraphicsStructures::CSpeedTreeWind::SetLeafRocking.

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    char pad0[0x70];
    float leafRocking[4];
    void SetLeafRocking(float a, float b, float c, float d);
};
}

// FUNCTION: 0x00A55DB0
void GraphicsStructures::CSpeedTreeWind::SetLeafRocking(float a, float b, float c, float d)
{
    leafRocking[0] = a;
    leafRocking[1] = b;
    leafRocking[2] = c;
    leafRocking[3] = d;
}
