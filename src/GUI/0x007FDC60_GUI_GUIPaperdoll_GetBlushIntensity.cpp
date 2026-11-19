namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2b4];
    float unk2B4;
    float GetBlushIntensity();
};
}
// FUNCTION: 0x007FDC60
float GUI::GUIPaperdoll::GetBlushIntensity()
{
    return unk2B4;
}
