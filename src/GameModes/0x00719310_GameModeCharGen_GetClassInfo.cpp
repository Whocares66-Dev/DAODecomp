// Candidate for 0x00719310 GameModeCharGen::GetClassInfo.

struct ClassInfo {
    void* unk0;
    void* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeCharGen : public GameMode {
public:
    virtual void* GetClassInfo();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00719310
void* GameModeCharGen::GetClassInfo()
{
    static unsigned s_guard = 0;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}
