class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModePartyPicker {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GameModePartyPicker::ClassNode GameModePartyPicker::s_classInfo;

// FUNCTION: 0x0076AAF0
void* GameModePartyPicker::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}
