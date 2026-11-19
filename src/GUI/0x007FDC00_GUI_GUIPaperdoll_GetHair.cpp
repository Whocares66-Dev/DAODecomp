namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x29c];
    float unk29C;
    float GetHair();
};
}
// FUNCTION: 0x007FDC00
float GUI::GUIPaperdoll::GetHair()
{
    return unk29C;
}
