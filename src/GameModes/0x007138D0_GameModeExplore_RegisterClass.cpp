namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class GameMode : public SmartData::SmartObject {
public:
    static void* StaticClassInfo();
    void RegisterMessageHandlers();
};

struct GameModeExploreClassInfo {
    int id;
    void* parent;
};

// keeps its own GameModeExplore: C2352 'SmartData::SmartObject::RegisterClass' : illegal call of non-static member function
class GameModeExplore : public GameMode {
public:
    static GameModeExploreClassInfo s_classInfo;
    // Stand-in for the inlined GetClassInfo guard: its function-local static
    // is the library's GameModeExplore::GetClassInfo::s_guard.
    __forceinline static void GetClassInfo() {
        static int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = GameMode::StaticClassInfo();
        }
    }
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x007138D0
void GameModeExplore::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.id == -1) {
        int* p = (int*)GameMode::StaticClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        RegisterMessageHandlers();
    }
}
