namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIGeneralScoreboard {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GUIGeneralScoreboard::ClassNode GUIGeneralScoreboard::s_classInfo;

// FUNCTION: 0x0072D640
void* GUIGeneralScoreboard::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
}
