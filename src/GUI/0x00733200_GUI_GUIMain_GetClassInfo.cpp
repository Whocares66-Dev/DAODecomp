// Candidate for 0x00733200 GUI::GUIMain::GetClassInfo.

namespace GUI {

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIMain {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GUIMain::ClassNode GUIMain::s_classInfo;

// FUNCTION: 0x00733200
void* GUIMain::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

}
