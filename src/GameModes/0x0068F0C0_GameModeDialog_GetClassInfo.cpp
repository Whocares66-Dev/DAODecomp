// Candidate for 0x0068F0C0 GameModeDialog::GetClassInfo. Check: python tools/daocheck.py <this file>

class GameMode {
public:
    static void* StaticClassInfo();
};

struct GameModeDialogClassInfo {
    int unk0;
    void* parent;
};

class GameModeDialog : public GameMode {
public:
    static GameModeDialogClassInfo s_classInfo;
    static void* GetClassInfo();
};

// FUNCTION: 0x0068F0C0
void* GameModeDialog::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}
