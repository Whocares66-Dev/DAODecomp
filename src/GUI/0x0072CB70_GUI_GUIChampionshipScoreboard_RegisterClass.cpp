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
    char pad0[0x9c - 4];
};

class GUIChampionshipScoreboard : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    void RegisterClass();
    char pad1[0xd8 - 0x9c];
};
}

GUI::GUIChampionshipScoreboard::ClassNode GUI::GUIChampionshipScoreboard::s_classInfo;

unsigned GUI::GUIChampionshipScoreboard::GetClassInfo::s_guard;

// FUNCTION: 0x0072CB70
void GUI::GUIChampionshipScoreboard::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        if (((ClassNode*)GUIScene::GetClassInfo())->unk0 == -1) {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
