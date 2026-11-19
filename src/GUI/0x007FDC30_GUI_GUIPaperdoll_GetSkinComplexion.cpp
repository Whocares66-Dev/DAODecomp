namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2a8];
    float unk2A8;
    float GetSkinComplexion();
};
}
// FUNCTION: 0x007FDC30
float GUI::GUIPaperdoll::GetSkinComplexion()
{
    return unk2A8;
}
