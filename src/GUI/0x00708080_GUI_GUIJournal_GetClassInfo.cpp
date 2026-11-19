namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    virtual void* GetClassInfo();
};

class GUIJournal : public GUIScene {
public:
    static ClassNode s_classInfo;
    virtual void* GetClassInfo();
};

}

// FUNCTION: 0x00708080
void* GUI::GUIJournal::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
