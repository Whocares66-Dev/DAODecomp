namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2bc];
    float unk2BC;
    float GetLipIntensity();
};
}
// FUNCTION: 0x007FDC80
float GUI::GUIPaperdoll::GetLipIntensity()
{
    return unk2BC;
}
