// Candidate for 0x0071F7C0 GUI::GUICredits::RegisterClass.

namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace GUI {

struct ClassNode {
    int id;
    void* parent;
};

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICredits : public SmartData::SmartObject {
public:
    static ClassNode s_classInfo;
    __forceinline void* GetClassInfo()
    {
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

// FUNCTION: 0x0071F7C0
void GUI::GUICredits::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.id == -1) {
        if (*(int*)GUIScene::GetClassInfo() == -1) {
            SmartObject::RegisterClass();
        }
    }
}
