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
    void RegisterClass();
};

class GUILevelUp : public GUICharGenBase {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    void RegisterClass();
    void RegisterMessageHandlers();
};

}

GUI::GUICharGenBase::ClassNode GUI::GUICharGenBase::s_classInfo;
unsigned GUI::GUICharGenBase::GetClassInfo::s_guard;
GUI::GUILevelUp::ClassNode GUI::GUILevelUp::s_classInfo;
unsigned GUI::GUILevelUp::GetClassInfo::s_guard;

// FUNCTION: 0x00734110
void GUI::GUILevelUp::RegisterClass()
{
    if ((GUILevelUp::GetClassInfo::s_guard & 1) == 0) {
        GUILevelUp::GetClassInfo::s_guard = GUILevelUp::GetClassInfo::s_guard | 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard = GUICharGenBase::GetClassInfo::s_guard | 1;
            GUICharGenBase::s_classInfo.parent = GUIScene::GetClassInfo();
        }
        s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    if (s_classInfo.unk0 == -1) {
        GUICharGenBase::RegisterClass();
        RegisterMessageHandlers();
    }
}
