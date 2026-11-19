namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

class GUICharGen {
public:
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

}

GUI::ClassNode GUI::GUICharGenBase::s_classInfo;
GUI::ClassNode GUI::GUICharGen::s_classInfo;
int GUI::GUICharGenBase::GetClassInfo::s_guard;

// FUNCTION: 0x00739890
void* GUI::GUICharGen::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((GUI::GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUI::GUICharGenBase::GetClassInfo::s_guard = GUI::GUICharGenBase::GetClassInfo::s_guard | 1;
            GUI::GUICharGenBase::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
        s_classInfo.parent = &GUI::GUICharGenBase::s_classInfo;
    }
    return &s_classInfo;
}
