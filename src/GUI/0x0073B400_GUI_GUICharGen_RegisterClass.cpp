namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace GUI {

class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUI::GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterMessageHandlers();
    void RegisterClass();
};

class GUICharGen : public GUICharGenBase {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static GUICharGenBase::ClassNode s_classInfo;
    void RegisterMessageHandlers();
    void RegisterClass();
};

GUICharGenBase::ClassNode GUICharGenBase::s_classInfo;
unsigned GUICharGenBase::GetClassInfo::s_guard;
GUICharGenBase::ClassNode GUICharGen::s_classInfo;
unsigned GUICharGen::GetClassInfo::s_guard;

// FUNCTION: 0x0073B400
void GUICharGen::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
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

}
