// Candidate for 0x0072E790 GUI::GUIStartMenu::GetClassInfo.

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStartMenu {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUIStartMenu::ClassNode GUI::GUIStartMenu::s_classInfo;

// FUNCTION: 0x0072E790
void* GUI::GUIStartMenu::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
