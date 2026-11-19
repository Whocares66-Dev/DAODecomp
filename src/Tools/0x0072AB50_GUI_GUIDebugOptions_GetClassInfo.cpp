// Candidate for 0x0072AB50 GUI::GUIDebugOptions::GetClassInfo.

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIDebugOptions {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    int* GetClassInfo();
};
}

GUI::GUIDebugOptions::ClassNode GUI::GUIDebugOptions::s_classInfo;

// FUNCTION: 0x0072AB50
int* GUI::GUIDebugOptions::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return (int*)&s_classInfo;
}
