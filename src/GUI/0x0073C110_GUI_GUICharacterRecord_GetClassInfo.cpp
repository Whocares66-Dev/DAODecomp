namespace GUI {

class GUIScene {
public:
    static void* GetClassInfo();
};

struct ClassNode {
    int unk0;
    void* parent;
};

class GUICharacterRecord : public GUIScene {
public:
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

ClassNode GUICharacterRecord::s_classInfo;

}

// FUNCTION: 0x0073C110
void* GUI::GUICharacterRecord::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
