namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class GameMode : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterMessageHandlers();
};

class ClassNode {
public:
    int value;
    int parent;
};

extern unsigned int DAT_00c34f50;

class GameModeCutscene : public GameMode {
public:
    void RegisterClass();
    void RegisterMessageHandlers();
    static ClassNode s_classInfo;
};

// FUNCTION: 0x00692DA0
void GameModeCutscene::RegisterClass()
{
    if ((DAT_00c34f50 & 1) == 0) {
        DAT_00c34f50 = DAT_00c34f50 | 1;
        GameModeCutscene::s_classInfo.parent = (int)GameMode::StaticClassInfo();
    }
    if (GameModeCutscene::s_classInfo.value != -1) {
        return;
    }
    int* p = GameMode::StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        GameMode::RegisterMessageHandlers();
    }
    RegisterMessageHandlers();
}
