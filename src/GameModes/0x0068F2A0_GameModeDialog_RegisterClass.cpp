#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}



class GameMode : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterMessageHandlers();
};

struct GameModeClassInfo {
    int self;
    int parent;
};

class GameModeDialog : public GameMode {
public:
    static GameModeClassInfo s_classInfo;
    __forceinline static void* GetClassInfo();
    void RegisterClass();
    void RegisterHandler_SelectResponseMessage();
    void RegisterHandler_SkipDialogMessage();
};

GameModeClassInfo GameModeDialog::s_classInfo;

__forceinline void* GameModeDialog::GetClassInfo()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = (int)GameMode::StaticClassInfo();
    }
    return &s_classInfo;
}

// FUNCTION: 0x0068F2A0
void GameModeDialog::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.self == -1) {
        int* p = GameMode::StaticClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            RegisterMessageHandlers();
        }
        ((GameModeDialog*)MessageRegistry::Get())->RegisterHandler_SelectResponseMessage();
        ((GameModeDialog*)MessageRegistry::Get())->RegisterHandler_SkipDialogMessage();
    }
}
