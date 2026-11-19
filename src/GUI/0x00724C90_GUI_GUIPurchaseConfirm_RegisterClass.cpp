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

class GUIPurchaseConfirm : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
    void* RegisterClass();
    void* RegisterMessageHandlers();
};

GUIPurchaseConfirm::ClassNode GUIPurchaseConfirm::s_classInfo;
}

// FUNCTION: 0x00724C90
void* GUI::GUIPurchaseConfirm::RegisterClass()
{
    void* r = (void*)1;
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        r = GUIScene::GetClassInfo();
        s_classInfo.parent = r;
    }
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
        }
        return RegisterMessageHandlers();
    }
    return r;
}
