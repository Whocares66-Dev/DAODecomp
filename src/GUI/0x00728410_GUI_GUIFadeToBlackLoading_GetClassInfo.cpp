namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIFadeToBlackLoading {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUIFadeToBlackLoading::ClassNode GUI::GUIFadeToBlackLoading::s_classInfo;

// FUNCTION: 0x00728410
void* GUI::GUIFadeToBlackLoading::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
