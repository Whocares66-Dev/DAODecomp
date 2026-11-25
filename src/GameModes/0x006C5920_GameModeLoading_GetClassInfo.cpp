// Candidate for 0x006C5920 GameModeLoading::GetClassInfo.

#include "GameModeLoading.h"
#include "GameMode.h"

struct GameModeLoadingClassInfo {
    int id;
    void* parent;
};


// FUNCTION: 0x006C5920
Messages::ClassInfo* GameModeLoading::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    return (Messages::ClassInfo*)(&s_classInfo);
}
