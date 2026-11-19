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

struct ClassNode {
    int id;
    void* parent;
};

class GUIArmyControl : public GUIScene {
public:
    static ClassNode s_classInfo;
    static __forceinline void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    void RegisterClass();
};
}

GUI::ClassNode GUI::GUIArmyControl::s_classInfo = { -1, 0 };

// FUNCTION: 0x0072B330
void GUI::GUIArmyControl::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.id == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
