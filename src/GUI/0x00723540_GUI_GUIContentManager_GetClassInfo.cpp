namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIContentManager {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUIContentManager::ClassNode GUI::GUIContentManager::s_classInfo;

// FUNCTION: 0x00723540
void* GUI::GUIContentManager::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
