class GUIScene {
public:
    static void* GetClassInfo();
};

namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUITournamentScoreboard {
public:
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

ClassNode GUITournamentScoreboard::s_classInfo;

// FUNCTION: 0x0072BF80
void* GUITournamentScoreboard::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

}
