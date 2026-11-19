namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x220];
    float unk220;
    float GetEyeShape();
};
}
// FUNCTION: 0x007FDB70
float GUI::GUIPaperdoll::GetEyeShape()
{
    return unk220;
}
