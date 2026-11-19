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

class GUIFadeToBlackLoading : public GUI::GUIScene {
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

GUI::GUIFadeToBlackLoading::ClassNode GUI::GUIFadeToBlackLoading::s_classInfo;
unsigned GUI::GUIFadeToBlackLoading::GetClassInfo::s_guard;

// FUNCTION: 0x00728DC0
void GUI::GUIFadeToBlackLoading::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        void* p = GUIScene::GetClassInfo();
        if (*(int*)p == -1) {
            SmartData::SmartObject::RegisterClass();
        }
        RegisterMessageHandlers();
        return;
    }
}
