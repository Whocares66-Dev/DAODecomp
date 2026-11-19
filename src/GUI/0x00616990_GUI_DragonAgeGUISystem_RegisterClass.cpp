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

class DragonAgeGUISystem : public GUISystem {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static GUISystem::ClassInfo s_classInfo;
    void RegisterClass();
    void RegisterMessageHandlers();
};

}

// FUNCTION: 0x00616990
void GUI::DragonAgeGUISystem::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        if ((GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUISystem::GetClassInfo::s_guard = GUISystem::GetClassInfo::s_guard | 1;
            GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        s_classInfo.parent = &GUISystem::s_classInfo;
    }
    if (s_classInfo.id == -1) {
        GUISystem::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
