// Candidate for 0x0069E520 CCCreature::DestroyStatsFloaty.

namespace GUI {
class GUIFloatyLayer {
public:
    void RemoveFloaty(unsigned int *floatyId);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class CCCreature {
public:
    int pad0[0xC64 / 4];          // 0x000 - 0xC63
    unsigned int *statsFloaty;    // 0xC64
    void DestroyStatsFloaty();
};

// FUNCTION: 0x0069E520
void CCCreature::DestroyStatsFloaty()
{
    if (statsFloaty != 0)
    {
        FloatyLayer::Get()->RemoveFloaty(statsFloaty);
        statsFloaty = 0;
    }
}
