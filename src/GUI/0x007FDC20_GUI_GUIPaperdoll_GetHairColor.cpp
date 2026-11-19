namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2a4];
    float unk2A4;
    float GetHairColor();
};
}
// FUNCTION: 0x007FDC20
float GUI::GUIPaperdoll::GetHairColor()
{
    return unk2A4;
}
