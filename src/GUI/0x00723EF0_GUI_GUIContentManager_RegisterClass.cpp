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

class GUIContentManager : public GUIScene {
public:
    static ClassNode s_classInfo;
    static int* GetClassInfo() {
        static int s_guard;
        return &s_guard;
    }
    void RegisterMessageHandlers();
    void RegisterClass();
};
}

// FUNCTION: 0x00723EF0
void GUI::GUIContentManager::RegisterClass()
{
    int* guard = GUIContentManager::GetClassInfo();
    if ((*guard & 1) == 0) {
        *guard |= 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.id != -1) {
        return;
    }
    int* p = (int*)GUIScene::GetClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
    }
    RegisterMessageHandlers();
}
