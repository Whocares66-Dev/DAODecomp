namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2b0];
    float unk2B0;
    float GetBlushColor();
};
}
// FUNCTION: 0x007FDC50
float GUI::GUIPaperdoll::GetBlushColor()
{
    return unk2B0;
}
