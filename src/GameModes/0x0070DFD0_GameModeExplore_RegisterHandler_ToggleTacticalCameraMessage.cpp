#include "ToggleTacticalCameraMessage.h"  // verified class header (tools/adopt.py)
// The registry's legacy send facade conflicts with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

struct GameModeClassInfo {
    int unk0;
    void* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T unsigned
#define DAOH_STATIC_s_classInfo GameModeClassInfo
#include <GameModeExplore.h>

class ToggleTacticalCameraHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        bool (GameModeExplore::*fn)(void*);
        int adj;
    } target;
};

extern int DAT_00B165B4;

// FUNCTION: 0x0070DFD0
void GameModeExplore::RegisterHandler_ToggleTacticalCameraMessage() {
    ToggleTacticalCameraHandler* h = (ToggleTacticalCameraHandler*)operator_new(0x10);
    ToggleTacticalCameraHandler* result;
    if (h != 0) {
        h->vptr = &DAT_00B165B4;
        ToggleTacticalCameraHandler::Target v;
        v.fn = &GameModeExplore::HandleMessage_ToggleTacticalCameraMessage;
        v.adj = 0;
        h->target = v;
        result = h;
    } else {
        result = 0;
    }
    h = result;
    if ((ToggleTacticalCameraMessage::GetType::s_guard & 1) == 0) {
        ToggleTacticalCameraMessage::GetType::s_guard = ToggleTacticalCameraMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleTacticalCameraMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    {
        if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
            GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
            GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
        }
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&ToggleTacticalCameraMessage::s_classInfo, (unsigned int)h);
}
