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

class GUICrafting : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterClass();
    void RegisterMessageHandlers();
};
}

GUI::GUICrafting::ClassNode GUI::GUICrafting::s_classInfo;
unsigned GUI::GUICrafting::GetClassInfo::s_guard;

// FUNCTION: 0x00727570
void GUI::GUICrafting::RegisterClass()
{
    unsigned& s_guard = GetClassInfo::s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            ((SmartData::SmartObject*)this)->RegisterClass();
        }
        RegisterMessageHandlers();
    }
}
