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

class GUIPartyPicker : public GUI::GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
    __forceinline void* GetClassInfo(int)
    {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    void RegisterClass();
};
}

GUI::GUIPartyPicker::ClassNode GUI::GUIPartyPicker::s_classInfo;

// FUNCTION: 0x0072B570
void GUI::GUIPartyPicker::RegisterClass()
{
    GetClassInfo(0);
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUI::GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
