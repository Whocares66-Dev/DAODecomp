namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class GameMode {
public:
    static void* StaticClassInfo();
    void RegisterMessageHandlers();
};

struct GameModeLoadingClassInfo {
    int id;
    void* parent;
};

class GameModeLoading : public SmartData::SmartObject {
public:
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    static GameModeLoadingClassInfo s_classInfo;
    void RegisterClass();
};

// FUNCTION: 0x006C6190
void GameModeLoading::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    if (s_classInfo.id == -1) {
        int* p = (int*)GameMode::StaticClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            ((GameMode*)this)->RegisterMessageHandlers();
            return;
        }
    }
}
