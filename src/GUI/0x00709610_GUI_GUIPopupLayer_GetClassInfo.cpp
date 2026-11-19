namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    void* GetClassInfo();
};

class GUIPopupLayer : public GUIScene {
public:
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

}

// FUNCTION: 0x00709610
void* GUI::GUIPopupLayer::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
