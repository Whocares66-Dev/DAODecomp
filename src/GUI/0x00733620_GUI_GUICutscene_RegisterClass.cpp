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

class GUICutscene : public GUIScene {
public:
    struct ClassNode {
        int id;
        void* parent;
    };
    static ClassNode s_classInfo;
    __forceinline void* GetClassInfo();
    void RegisterClass();
};

GUICutscene::ClassNode GUICutscene::s_classInfo;

__forceinline void* GUICutscene::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

// FUNCTION: 0x00733620
void GUICutscene::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.id == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
        }
    }
}
}
