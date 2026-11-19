namespace GUI {

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};

class GUILevelUp : public GUICharGenBase {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

}

GUI::GUICharGenBase::ClassNode GUI::GUICharGenBase::s_classInfo;
unsigned GUI::GUICharGenBase::GetClassInfo::s_guard;
GUI::GUILevelUp::ClassNode GUI::GUILevelUp::s_classInfo;

// FUNCTION: 0x00733AA0
void* GUI::GUILevelUp::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard = GUICharGenBase::GetClassInfo::s_guard | 1;
            GUICharGenBase::s_classInfo.parent = GUIScene::GetClassInfo();
        }
        s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    return &s_classInfo;
}
