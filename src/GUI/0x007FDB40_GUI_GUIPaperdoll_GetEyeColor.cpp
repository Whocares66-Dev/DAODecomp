namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x214];
    float unk214;
    float GetEyeColor();
};
}
// FUNCTION: 0x007FDB40
float GUI::GUIPaperdoll::GetEyeColor()
{
    return unk214;
}
