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

class GameModeFlyCam : public GameMode {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
    void RegisterClass();
};

GameModeFlyCam::ClassNode GameModeFlyCam::s_classInfo;

void* GameModeFlyCam::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}

// FUNCTION: 0x0076DDA0
void GameModeFlyCam::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GameMode::StaticClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
            return;
        }
    }
}
