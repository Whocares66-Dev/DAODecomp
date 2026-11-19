namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUITactics : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUITactics::ClassNode GUI::GUITactics::s_classInfo;

// FUNCTION: 0x0072DB40
void* GUI::GUITactics::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
