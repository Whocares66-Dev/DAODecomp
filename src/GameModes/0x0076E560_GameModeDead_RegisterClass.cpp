struct ClassNode {
    int unk0;
    void* parent;
};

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

class GameModeDead : public GameMode {
public:
    struct ClassNode2 {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0076E560
void GameModeDead::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        if (*(int*)GameMode::StaticClassInfo() == -1) {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeDead::RegisterMessageHandlers();
    }
}
