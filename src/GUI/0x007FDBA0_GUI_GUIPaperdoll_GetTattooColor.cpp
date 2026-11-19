namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x284];
    float unk284;
    float GetTattooColor();
};
}
// FUNCTION: 0x007FDBA0
float GUI::GUIPaperdoll::GetTattooColor()
{
    return unk284;
}
