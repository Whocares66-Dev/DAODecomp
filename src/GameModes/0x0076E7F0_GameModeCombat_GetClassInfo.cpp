struct ClassNode {
    int unk0;
    void* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassNode
#include <GameModeExplore.h>

class GameModeCombat {
public:
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

ClassNode GameModeExplore::s_classInfo;
ClassNode GameModeCombat::s_classInfo;
int GameModeExplore::GetClassInfo::s_guard;

// FUNCTION: 0x0076E7F0
void* GameModeCombat::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
            GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
            GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
        }
        s_classInfo.parent = &GameModeExplore::s_classInfo;
    }
    return &s_classInfo;
}
