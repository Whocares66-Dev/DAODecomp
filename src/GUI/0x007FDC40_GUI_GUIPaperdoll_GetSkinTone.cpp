namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2ac];
    float unk2AC;
    float GetSkinTone();
};
}
// FUNCTION: 0x007FDC40
float GUI::GUIPaperdoll::GetSkinTone()
{
    return unk2AC;
}
