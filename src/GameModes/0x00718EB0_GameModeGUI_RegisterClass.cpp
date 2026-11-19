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

class GameModeGUI : public GameMode {
public:
    struct ClassInfo {
        int id;
        void* parent;
    };
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00718EB0
void GameModeGUI::RegisterClass()
{
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard = GameModeGUI::GetClassInfo::s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    if (s_classInfo.id == -1) {
        int* p = (int*)GameMode::StaticClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        RegisterMessageHandlers();
    }
}
