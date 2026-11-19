struct GameModeClassInfo {
    int unk0;
    void* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_STATIC_s_classInfo GameModeClassInfo
#include <GameModeExplore.h>

// FUNCTION: 0x0070B4B0
void* GameModeExplore::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}
