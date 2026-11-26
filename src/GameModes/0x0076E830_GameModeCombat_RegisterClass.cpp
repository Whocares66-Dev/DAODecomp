struct ClassNode {
    int unk0;
    void* parent;
};

#include "GameMode.h"

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassNode
#include <GameModeExplore.h>

class GameModeCombat : public GameModeExplore {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    int RegisterClass();
};


// FUNCTION: 0x0076E830
int GameModeCombat::RegisterClass()
{
    if ((GameModeCombat::GetClassInfo::s_guard & 1) == 0) {
        GameModeCombat::GetClassInfo::s_guard = GameModeCombat::GetClassInfo::s_guard | 1;
        if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
            GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
            GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
        }
        GameModeCombat::s_classInfo.parent = &GameModeExplore::s_classInfo;
    }
    if (GameModeCombat::s_classInfo.unk0 == -1) {
        return GameModeExplore::RegisterClass();
    }
    return 0;
}
