// Candidate for 0x00707C20 GUI::GUIAchievementUnlocked::Clone.

#include "Resources.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIScene {
public:
    virtual void Close();
    int pad0[48];
};

class GUIAchievementUnlocked : public GUIScene {
public:
    GUIAchievementUnlocked(const GUIAchievementUnlocked& other);
    int pad1[(0x148 - 0xC4) / 4];
    Resources iconRes;
    bool loaded;
    virtual void Close();
    virtual void* Clone();
};
}

// FUNCTION: 0x00707C20
void* GUI::GUIAchievementUnlocked::Clone()
{
    return new GUIAchievementUnlocked(*this);
}
