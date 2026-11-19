// Candidate for 0x00A55C80 GraphicsStructures::CSpeedTreeWind::OscillationParameters::OscillationParameters.

extern float DAT_00AE72F8;
extern float DAT_00ADEF1C;
extern float DAT_00AF7498;
extern float DAT_00AF7614;

namespace GraphicsStructures {
namespace CSpeedTreeWind {
class OscillationParameters {
public:
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    OscillationParameters();
};
}
}

using namespace GraphicsStructures::CSpeedTreeWind;

// FUNCTION: 0x00A55C80
GraphicsStructures::CSpeedTreeWind::OscillationParameters::OscillationParameters()
{
    unk0 = DAT_00AE72F8;
    unk4 = DAT_00ADEF1C;
    unk8 = DAT_00AF7498;
    unkC = DAT_00AF7614;
}
