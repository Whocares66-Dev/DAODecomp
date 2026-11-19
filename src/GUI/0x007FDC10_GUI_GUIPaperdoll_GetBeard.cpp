namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2a0];
    float unk2A0;
    float GetBeard();
};
}
// FUNCTION: 0x007FDC10
float GUI::GUIPaperdoll::GetBeard()
{
    return unk2A0;
}
