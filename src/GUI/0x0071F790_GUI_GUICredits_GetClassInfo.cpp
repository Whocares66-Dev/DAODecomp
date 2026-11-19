// Candidate for 0x0071F790 GUI::GUICredits::GetClassInfo.

namespace GUI {

struct ClassNode {
    int id;
    void* parent;
};

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICredits {
public:
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

}

// FUNCTION: 0x0071F790
void* GUI::GUICredits::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
