namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUISkills {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GUISkills::ClassNode GUISkills::s_classInfo;

// FUNCTION: 0x0072FB60
void* GUISkills::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
}
