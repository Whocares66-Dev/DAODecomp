namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {

class GUISystem {
public:
    struct ClassInfo {
        int id;
        void* parent;
    };
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
    void RegisterClass();
    void RegisterMessageHandlers();
};

}

// FUNCTION: 0x005246C0
void GUI::GUISystem::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = IGUISystem::StaticClassIdPtr();
    }
    if (s_classInfo.id == -1) {
        int* p = (int*)IGUISystem::StaticClassIdPtr();
        if (*p == -1) {
            SmartData::SmartObject* so = (SmartData::SmartObject*)this;
            so->RegisterClass();
        }
        RegisterMessageHandlers();
        return;
    }
}
