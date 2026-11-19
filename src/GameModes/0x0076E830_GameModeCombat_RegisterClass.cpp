struct ClassNode {
    int unk0;
    void* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeExplore {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterClass();
};

class GameModeCombat : public GameModeExplore {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterClass();
};

ClassNode GameModeExplore::s_classInfo;
ClassNode GameModeCombat::s_classInfo;
int GameModeExplore::GetClassInfo::s_guard;
int GameModeCombat::GetClassInfo::s_guard;

// FUNCTION: 0x0076E830
void GameModeCombat::RegisterClass()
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
        GameModeExplore::RegisterClass();
        return;
    }
}
