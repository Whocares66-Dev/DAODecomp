// Candidate for 0x00610B10 GUI::DragonAgeGUISystem::GetClassInfo.

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

// Guard word of GUI::GUISystem::GetClassInfo (no name in the address library).
extern unsigned DAT_00C31624;

namespace GUI {
class GUISystem {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};

class DragonAgeGUISystem {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

GUI::GUISystem::ClassNode GUI::GUISystem::s_classInfo;
GUI::DragonAgeGUISystem::ClassNode GUI::DragonAgeGUISystem::s_classInfo;

// FUNCTION: 0x00610B10
void* GUI::DragonAgeGUISystem::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C31624 & 1) == 0) {
            DAT_00C31624 = DAT_00C31624 | 1;
            GUI::GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    return &s_classInfo;
}
