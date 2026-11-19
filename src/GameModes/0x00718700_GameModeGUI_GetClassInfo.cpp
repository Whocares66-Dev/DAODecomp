// Candidate for 0x00718700 GameModeGUI::GetClassInfo. Check: python tools/daocheck.py <this file>

struct ClassInfoData {
    int unk0;
    void* parent;
};

class GameMode {
public:
    virtual ~GameMode();
    static void* StaticClassInfo();
    int pad[0x84 / 4];
};

class GameModeGUI : public GameMode {
public:
    virtual void* GetClassInfo();
    virtual ~GameModeGUI();
    static ClassInfoData s_classInfo;
};

// FUNCTION: 0x00718700
void* GameModeGUI::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}
