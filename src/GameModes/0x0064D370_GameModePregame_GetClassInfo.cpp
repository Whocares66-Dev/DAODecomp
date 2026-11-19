class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModePregame {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GameModePregame::ClassNode GameModePregame::s_classInfo;

// FUNCTION: 0x0064D370
void* GameModePregame::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}
