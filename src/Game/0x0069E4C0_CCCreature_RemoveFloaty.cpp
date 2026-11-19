// Candidate for 0x0069E4C0 CCCreature::RemoveFloaty.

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
    int pad0[0xC6C / 4];                   // 0x000 - 0xC6B
    unsigned int *offscreenIndicatorFloaty; // 0xC6C
    void RemoveFloaty();
};

// FUNCTION: 0x0069E4C0
void CCCreature::RemoveFloaty()
{
    if (offscreenIndicatorFloaty != 0)
    {
        FloatyLayer::Get()->RemoveFloaty(offscreenIndicatorFloaty);
        offscreenIndicatorFloaty = 0;
    }
}
