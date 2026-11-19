namespace SmartData {
class SmartObject {
public:
    virtual ~SmartObject() {}
    void* RegisterClass();
};
}

namespace GUI {

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIMainMenu : public SmartData::SmartObject {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    virtual void* GetClassInfo();
    void RegisterClass();
};

GUIMainMenu::ClassNode GUIMainMenu::s_classInfo;

__forceinline void* GUIMainMenu::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

}

// FUNCTION: 0x0072E190
void GUI::GUIMainMenu::RegisterClass()
{
    GUIMainMenu::GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
