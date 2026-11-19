// Candidate for 0x00727540 GUI::GUICrafting::GetClassInfo. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICrafting {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUICrafting::ClassNode GUI::GUICrafting::s_classInfo;

// FUNCTION: 0x00727540
void* GUI::GUICrafting::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
