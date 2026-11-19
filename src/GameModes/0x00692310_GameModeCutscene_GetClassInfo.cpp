class GameMode {
public:
    static void* StaticClassInfo();
};

struct ClassNode {
    int unk0;
    void* parent;
};

class GameModeCutscene {
public:
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

ClassNode GameModeCutscene::s_classInfo;

// FUNCTION: 0x00692310
void* GameModeCutscene::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}
