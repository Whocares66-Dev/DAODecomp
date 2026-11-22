// Candidate for 0x00710A40 GameModeExplore::RegisterHandler_SelectNextUsableObjectMessage.

// The registry's legacy Send facade is unrelated to the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "SelectNextUsableObjectMessage.h"
void* operator_new(unsigned int size);

// Function-local-static guards are not members exposed by the headers.
extern int DAT_00C360D0;
extern int DAT_00C1D264;
#define SelectNextUsableObjectMessage_GetType_guard DAT_00C360D0
#define GameMessage_GetType_guard DAT_00C1D264

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>

class SelectNextHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16530;

// FUNCTION: 0x00710A40
void GameModeExplore::RegisterHandler_SelectNextUsableObjectMessage() {
    SelectNextHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SelectNextUsableObjectMessage;
        SelectNextHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        SelectNextHandler* p = (SelectNextHandler*)mem;
        p->vptr = &DAT_00B16530;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectNextUsableObjectMessage_GetType_guard & 1) == 0) {
        SelectNextUsableObjectMessage_GetType_guard = SelectNextUsableObjectMessage_GetType_guard | 1;
        if ((GameMessage_GetType_guard & 1) == 0) {
            GameMessage_GetType_guard = GameMessage_GetType_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&SelectNextUsableObjectMessage::s_classInfo, (unsigned int)h);
}
