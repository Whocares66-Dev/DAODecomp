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

struct ClassInfoNode {
    int id;
    void* parent;
};

class GUIDebugOptions : public GUIScene {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassInfoNode s_classInfo;
    void RegisterClass();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x0072ABE0
void GUI::GUIDebugOptions::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.id == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
        }
        RegisterMessageHandlers();
    }
}
