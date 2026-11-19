namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2b8];
    float unk2B8;
    float GetLipColor();
};
}
// FUNCTION: 0x007FDC70
float GUI::GUIPaperdoll::GetLipColor()
{
    return unk2B8;
}
