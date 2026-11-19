// Candidate for 0x00A55DD0 GraphicsStructures::CSpeedTreeWind::SetLeafRustling.

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    char pad0[0x80];
    float leafRustling[4];
    void SetLeafRustling(float a, float b, float c, float d);
};
}

// FUNCTION: 0x00A55DD0
void GraphicsStructures::CSpeedTreeWind::SetLeafRustling(float a, float b, float c, float d)
{
    leafRustling[0] = a;
    leafRustling[1] = b;
    leafRustling[2] = c;
    leafRustling[3] = d;
}
