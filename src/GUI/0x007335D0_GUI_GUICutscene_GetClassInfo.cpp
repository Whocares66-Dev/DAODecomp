namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICutscene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GUICutscene::ClassNode GUICutscene::s_classInfo;

// FUNCTION: 0x007335D0
void* GUICutscene::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
}
