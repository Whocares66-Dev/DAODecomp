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

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIJournal : public GUIScene {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    void RegisterClass();
};

}

int GUI::GUIJournal::GetClassInfo::s_guard;

// FUNCTION: 0x007080B0
void GUI::GUIJournal::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            ((SmartData::SmartObject*)this)->RegisterClass();
            return;
        }
    }
}
