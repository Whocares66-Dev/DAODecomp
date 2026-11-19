namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x21c];
    float unk21C;
    float GetEyeShadowIntensity();
};
}
// FUNCTION: 0x007FDB60
float GUI::GUIPaperdoll::GetEyeShadowIntensity()
{
    return unk21C;
}
