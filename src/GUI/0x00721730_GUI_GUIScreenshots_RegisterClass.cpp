namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};

struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScreenshots : public GUI::GUIScene {
public:
    static ClassNode s_classInfo;
    void RegisterMessageHandlers();
    __forceinline static void* GetClassInfo() {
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

GUI::ClassNode GUI::GUIScreenshots::s_classInfo;

// FUNCTION: 0x00721730
void GUI::GUIScreenshots::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
        }
        RegisterMessageHandlers();
    }
}
