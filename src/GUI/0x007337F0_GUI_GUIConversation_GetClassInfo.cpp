namespace GUI {

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIConversation {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GUIConversation::ClassNode GUIConversation::s_classInfo;

// FUNCTION: 0x007337F0
void* GUIConversation::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

}
