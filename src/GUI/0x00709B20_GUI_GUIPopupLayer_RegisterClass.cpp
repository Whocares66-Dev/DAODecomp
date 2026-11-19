namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};

class GUIPopupLayer : public GUIScene {
public:
    static ClassNode s_classInfo;
    void RegisterClass();
    ClassNode* GetClassInfo();
    void RegisterMessageHandlers();
    char pad0[0x380];
};

}

namespace GUI {
}

__forceinline GUI::ClassNode* GUI::GUIPopupLayer::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

// FUNCTION: 0x00709B20
void GUI::GUIPopupLayer::RegisterClass()
{
    if (GetClassInfo()->unk0 == -1) {
        if (*(int*)GUI::GUIScene::GetClassInfo() == -1) {
            SmartData::SmartObject::RegisterClass();
        }
        RegisterMessageHandlers();
        return;
    }
}
