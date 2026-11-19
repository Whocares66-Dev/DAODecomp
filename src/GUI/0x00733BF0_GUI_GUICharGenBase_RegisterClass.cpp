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

GUICharGenBase::ClassNode GUICharGenBase::s_classInfo;
unsigned GUICharGenBase::GetClassInfo::s_guard;

// FUNCTION: 0x00733BF0
void GUICharGenBase::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
        }
        RegisterMessageHandlers();
    }
}

}
