namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x218];
    float unk218;
    float GetEyeShadowColor();
};
}
// FUNCTION: 0x007FDB50
float GUI::GUIPaperdoll::GetEyeShadowColor()
{
    return unk218;
}
