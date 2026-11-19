namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x28c];
    float unk28C;
    float GetEyebrows();
};
}
// FUNCTION: 0x007FDBC0
float GUI::GUIPaperdoll::GetEyebrows()
{
    return unk28C;
}
