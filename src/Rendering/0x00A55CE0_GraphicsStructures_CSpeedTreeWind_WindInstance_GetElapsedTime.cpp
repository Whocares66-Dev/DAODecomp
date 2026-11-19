namespace GraphicsStructures {
namespace CSpeedTreeWind {
class WindInstance {
public:
    char pad0[0x98];
    float unk98;
    float GetElapsedTime();
};
}
}
// FUNCTION: 0x00A55CE0
float GraphicsStructures::CSpeedTreeWind::WindInstance::GetElapsedTime()
{
    return unk98;
}
