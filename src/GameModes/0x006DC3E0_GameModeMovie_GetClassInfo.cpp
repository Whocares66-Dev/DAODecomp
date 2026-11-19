// Candidate for 0x006DC3E0 GameModeMovie::GetClassInfo. Check: python tools/daocheck.py <this file>

namespace GameMode {
void* StaticClassInfo();
}

struct ClassInfoRecord {
    int unk0;
    int parent;
};

class GameModeMovie {
public:
    static ClassInfoRecord s_classInfo;
    void* GetClassInfo();
};

extern int DAT_00C3594C;

// FUNCTION: 0x006DC3E0
void* GameModeMovie::GetClassInfo() {
    if ((DAT_00C3594C & 1) == 0) {
        DAT_00C3594C = DAT_00C3594C | 1;
        GameModeMovie::s_classInfo.parent = (int)GameMode::StaticClassInfo();
    }
    return &GameModeMovie::s_classInfo;
}
