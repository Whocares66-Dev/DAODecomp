// Candidate for 0x00A55CF0 GraphicsStructures::CSpeedTreeWind::SetResponseAndLimit. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    char pad0[8];
    float response;
    float limit;
    void SetResponseAndLimit(float response, float limit);
};
}

// FUNCTION: 0x00A55CF0
void GraphicsStructures::CSpeedTreeWind::SetResponseAndLimit(float response, float limit)
{
    this->response = response;
    this->limit = limit;
}
