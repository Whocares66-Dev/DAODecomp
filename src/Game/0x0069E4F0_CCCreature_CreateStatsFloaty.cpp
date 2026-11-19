// Candidate for 0x0069E4F0 CCCreature::CreateStatsFloaty.

namespace GUI {
class GUIFloatyLayer {
public:
    unsigned int AddFloaty(void* owner, int kind);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class CCCreature {
public:
    int pad0[0xC64 / 4];       // 0x000 - 0xC63
    unsigned int statsFloaty;  // 0xC64
    void CreateStatsFloaty();
};

// FUNCTION: 0x0069E4F0
void CCCreature::CreateStatsFloaty()
{
    if (statsFloaty == 0) {
        statsFloaty = FloatyLayer::Get()->AddFloaty(this, 1);
    }
}
