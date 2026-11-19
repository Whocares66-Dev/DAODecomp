// Candidate for 0x00707A20 GUI::GUIAchievementUnlocked::GetClassInfo.

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIAchievementUnlocked {
public:
    static void* GetClassInfo();
};
}

struct ClassNode {
    int id;
    void* parent;
};

extern int DAT_00C35E38;
extern ClassNode DAT_00C06678;

// FUNCTION: 0x00707A20
void* GUI::GUIAchievementUnlocked::GetClassInfo() {
    if ((DAT_00C35E38 & 1) == 0) {
        DAT_00C35E38 = DAT_00C35E38 | 1;
        DAT_00C06678.parent = GUI::GUIScene::GetClassInfo();
    }
    return &DAT_00C06678;
}
