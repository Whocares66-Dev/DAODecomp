namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

struct ClassNode {
    int id;
    void* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
    void RegisterMessageHandlers();
};

class GameModePartyPicker : public SmartData::SmartObject {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0076AB20
void GameModePartyPicker::RegisterClass()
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
        }
        RegisterMessageHandlers();
    }
}
