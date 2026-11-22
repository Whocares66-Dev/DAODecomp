// Candidate for 0x0070DEB0 GameModeExplore::RegisterHandler_MoveCharacterToLocationMessage.

// Expose the local-static guard absent from the shared base declaration.
// This adds only a nested type and a static member, not instance storage.
#define GameMessage() struct GetType { static int s_guard; }; GameMessage()
#include "MoveCharacterToLocationMessage.h"
#undef GameMessage
// The registry's unrelated legacy Send facade conflicts with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
void* operator_new(unsigned int size);

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>

class MoveCharacterHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1659C;

// FUNCTION: 0x0070DEB0
void GameModeExplore::RegisterHandler_MoveCharacterToLocationMessage() {
    MoveCharacterHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_MoveCharacterToLocationMessage;
        MoveCharacterHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        MoveCharacterHandler* p = (MoveCharacterHandler*)mem;
        p->vptr = &DAT_00B1659C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((MoveCharacterToLocationMessage::GetType::s_guard & 1) == 0) {
        MoveCharacterToLocationMessage::GetType::s_guard = MoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&MoveCharacterToLocationMessage::s_classInfo, (unsigned int)h);
}
