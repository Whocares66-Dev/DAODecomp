// Candidate for 0x0072B500 GUI::GUIPartyPicker::GetClassInfo.

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIPartyPicker : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUIPartyPicker::ClassNode GUI::GUIPartyPicker::s_classInfo;

// FUNCTION: 0x0072B500
void* GUI::GUIPartyPicker::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
