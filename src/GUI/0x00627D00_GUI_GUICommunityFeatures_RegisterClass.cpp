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

class GUICommunityFeatures {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    static struct {
        int id;
        void* parent;
    } s_classInfo;
    void RegisterMessageHandlers();
    void RegisterClass();
};
}

// FUNCTION: 0x00627D00
void GUI::GUICommunityFeatures::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.id == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            reinterpret_cast<SmartData::SmartObject*>(this)->RegisterClass();
        }
        RegisterMessageHandlers();
        return;
    }
}
