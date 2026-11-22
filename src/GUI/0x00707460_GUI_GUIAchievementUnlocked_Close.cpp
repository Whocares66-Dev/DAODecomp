// Candidate for 0x00707460 GUI::GUIAchievementUnlocked::Close.

#include "Resources.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIScene {
public:
    virtual void Close();
    int pad0[48];
};

class GUIAchievementUnlocked : public GUIScene {
public:
    int pad1[(0x148 - 0xC4) / 4];
    Resources iconRes;
    bool loaded;
    virtual void Close();
};
}

// FUNCTION: 0x00707460
void GUI::GUIAchievementUnlocked::Close()
{
    GUI::GUIScene::Close();
    iconRes.Release();
    loaded = false;
}
