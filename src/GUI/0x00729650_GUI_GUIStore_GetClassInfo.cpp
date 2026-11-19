// Candidate for 0x00729650 GUI::GUIStore::GetClassInfo. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStore : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUIStore::ClassNode GUI::GUIStore::s_classInfo;

// FUNCTION: 0x00729650
void* GUI::GUIStore::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
