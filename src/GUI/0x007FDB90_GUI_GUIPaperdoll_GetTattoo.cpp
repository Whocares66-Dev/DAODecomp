namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x280];
    float unk280;
    float GetTattoo();
};
}
// FUNCTION: 0x007FDB90
float GUI::GUIPaperdoll::GetTattoo()
{
    return unk280;
}
