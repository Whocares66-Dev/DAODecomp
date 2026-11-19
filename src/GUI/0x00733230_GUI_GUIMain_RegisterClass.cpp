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

class GUIMain : public GUIScene {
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
};

GUIMain::ClassNode GUIMain::s_classInfo;
unsigned GUIMain::GetClassInfo::s_guard;

// FUNCTION: 0x00733230
void GUIMain::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        void* p = GUIScene::GetClassInfo();
        if (*(int*)p == -1) {
            ((SmartData::SmartObject*)this)->SmartData::SmartObject::RegisterClass();
        }
    }
}

}
