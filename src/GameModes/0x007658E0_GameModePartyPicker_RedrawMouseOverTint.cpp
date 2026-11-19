// Candidate for 0x007658E0 GameModePartyPicker::RedrawMouseOverTint.

struct RgbTint {
    float r;
    float g;
    float b;
    RgbTint(const RgbTint& o) : r(o.r), g(o.g), b(o.b) {}
};

extern RgbTint g_partyPickerMouseOverTint;

class StageEntry {
public:
    char pad0[8];
    int state;
    void SetTint(RgbTint rgb, float amount);
};

class GameModePartyPicker {
public:
    static RgbTint s_mouseOverTint;
    static void __fastcall RedrawMouseOverTint(StageEntry* entry);
};

// FUNCTION: 0x007658E0
void __fastcall GameModePartyPicker::RedrawMouseOverTint(StageEntry* entry)
{
    switch (entry->state) {
    case 1:
        entry->SetTint(GameModePartyPicker::s_mouseOverTint, 0.0f);
        return;
    case 3:
    case 5:
        entry->SetTint(g_partyPickerMouseOverTint, 0.0f);
        return;
    default:
        entry->SetTint(GameModePartyPicker::s_mouseOverTint, 0.0f);
        return;
    }
}
