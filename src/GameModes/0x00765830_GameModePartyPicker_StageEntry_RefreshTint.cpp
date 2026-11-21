class CCCreature;
struct RgbTint {
    float r, g, b;
    RgbTint(const RgbTint& o) : r(o.r), g(o.g), b(o.b) {}
};
extern RgbTint g_partyPickerMouseOverTint;
namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    CCCreature* clone;
    int state;
    int sortKey;
    void SetTint(RgbTint rgb, float amount);
    void RefreshTint();
};
}
// FUNCTION: 0x00765830
void GameModePartyPicker::StageEntry::RefreshTint()
{
    static float s_unavailableTintAmount = 0.85f;
    switch (state) {
    case 1:
        SetTint(g_partyPickerMouseOverTint, 0.0f);
        break;
    case 3:
        SetTint(g_partyPickerMouseOverTint, s_unavailableTintAmount);
        break;
    default:
        SetTint(g_partyPickerMouseOverTint, 0.0f);
        break;
    }
}
