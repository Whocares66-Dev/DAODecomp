namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x294];
    float unk294;
    float GetEyebrowColor();
};
}
// FUNCTION: 0x007FDBE0
float GUI::GUIPaperdoll::GetEyebrowColor()
{
    return unk294;
}
