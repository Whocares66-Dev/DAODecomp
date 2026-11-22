// Candidate for 0x0070D9A0 GameModeExplore::RegisterHandler_FocusCameraOnObject.

// The registry header's unrelated send facade conflicts with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "FocusCameraOnObject.h"
void* operator_new(unsigned int size);

// Function-local initialization guard not exposed by the message header.
extern int DAT_00C1D264;
#define GameMessage_GetType_guard DAT_00C1D264

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>

class FocusCameraHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1647C;

// FUNCTION: 0x0070D9A0
void GameModeExplore::RegisterHandler_FocusCameraOnObject() {
    FocusCameraHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(FocusCameraOnObjectMessage*) = &GameModeExplore::HandleMessage_FocusCameraOnObject;
        FocusCameraHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        FocusCameraHandler* p = (FocusCameraHandler*)mem;
        p->vptr = &DAT_00B1647C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((FocusCameraOnObject::GetType::s_guard & 1) == 0) {
        FocusCameraOnObject::GetType::s_guard = FocusCameraOnObject::GetType::s_guard | 1;
        if ((GameMessage_GetType_guard & 1) == 0) {
            GameMessage_GetType_guard = GameMessage_GetType_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FocusCameraOnObject::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&FocusCameraOnObject::s_classInfo, (unsigned int)h);
}
