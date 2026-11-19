namespace GUI {
class GUIScene {
public:
    void* GetClassInfo();
};

class GUIPurchaseConfirm : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GUIPurchaseConfirm::ClassNode GUIPurchaseConfirm::s_classInfo;
}

// FUNCTION: 0x00724980
void* GUI::GUIPurchaseConfirm::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
