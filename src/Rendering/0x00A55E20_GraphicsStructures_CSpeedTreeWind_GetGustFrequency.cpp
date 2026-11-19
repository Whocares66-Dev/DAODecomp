namespace GraphicsStructures {
class CSpeedTreeWind {
public:
    char pad0[0x20];
    float unk20;
    float GetGustFrequency();
};
}
// FUNCTION: 0x00A55E20
float GraphicsStructures::CSpeedTreeWind::GetGustFrequency()
{
    return unk20;
}
