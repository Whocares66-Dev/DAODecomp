namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStore : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    __forceinline void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    void RegisterClass();
    void RegisterMessageHandlers();
};
}

GUI::GUIStore::ClassNode GUI::GUIStore::s_classInfo;

// FUNCTION: 0x0072A070
void GUI::GUIStore::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUI::GUIScene::GetClassInfo();
        if (*p == -1) {
            ((SmartData::SmartObject*)this)->RegisterClass();
        }
        RegisterMessageHandlers();
    }
}
