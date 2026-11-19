namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x298];
    float unk298;
    float GetHeadPreset();
};
}
// FUNCTION: 0x007FDBF0
float GUI::GUIPaperdoll::GetHeadPreset()
{
    return unk298;
}
