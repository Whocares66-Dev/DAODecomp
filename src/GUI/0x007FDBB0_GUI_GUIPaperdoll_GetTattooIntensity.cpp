namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x288];
    float unk288;
    float GetTattooIntensity();
};
}
// FUNCTION: 0x007FDBB0
float GUI::GUIPaperdoll::GetTattooIntensity()
{
    return unk288;
}
