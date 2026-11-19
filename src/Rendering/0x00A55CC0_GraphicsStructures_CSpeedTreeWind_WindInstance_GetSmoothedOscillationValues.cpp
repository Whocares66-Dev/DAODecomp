// Candidate for 0x00A55CC0 GraphicsStructures::CSpeedTreeWind::WindInstance::GetSmoothedOscillationValues. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance;
};

class CSpeedTreeWind::WindInstance {
public:
    char pad0[0x58];
    float unk58;
    char pad1[0xC];
    float unk68;
    char pad2[0xC];
    float unk78;
    void GetSmoothedOscillationValues(float* out3);
};
}

// FUNCTION: 0x00A55CC0
void GraphicsStructures::CSpeedTreeWind::WindInstance::GetSmoothedOscillationValues(float* out3)
{
    out3[0] = unk58;
    out3[1] = unk68;
    out3[2] = unk78;
}
