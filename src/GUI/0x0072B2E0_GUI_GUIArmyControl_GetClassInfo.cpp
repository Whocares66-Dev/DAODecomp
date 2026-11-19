namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIArmyControl {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUIArmyControl::ClassNode GUI::GUIArmyControl::s_classInfo;

// FUNCTION: 0x0072B2E0
void* GUI::GUIArmyControl::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
