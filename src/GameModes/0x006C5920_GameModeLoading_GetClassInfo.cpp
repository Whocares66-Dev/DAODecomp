// Candidate for 0x006C5920 GameModeLoading::GetClassInfo.

class GameMode {
public:
    static void* StaticClassInfo();
};

struct GameModeLoadingClassInfo {
    int id;
    void* parent;
};

class GameModeLoading {
public:
    static GameModeLoadingClassInfo s_classInfo;
    void* GetClassInfo();
};

// FUNCTION: 0x006C5920
void* GameModeLoading::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}
