// Candidate for 0x00713640 GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetMessage.

// The registry header's legacy send facade conflicts with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Supply the omitted GameMessage local-static guard without changing any layout.
// s_classInfo occurs in Message, GameMessage, then the concrete message.
#define DAOH_GUARD_0 s_classInfo
#define DAOH_GUARD_1 s_classInfo; struct GetType { static unsigned int s_guard; }
#define DAOH_GUARD_2 s_classInfo
#define DAOH_GUARD_CAT_(a, b) a##b
#define DAOH_GUARD_CAT(a, b) DAOH_GUARD_CAT_(a, b)
#define s_classInfo DAOH_GUARD_CAT(DAOH_GUARD_, __COUNTER__)
#include "PerformSecondaryActionOnTargetMessage.h"
#undef s_classInfo
#undef DAOH_GUARD_CAT
#undef DAOH_GUARD_CAT_
#undef DAOH_GUARD_2
#undef DAOH_GUARD_1
#undef DAOH_GUARD_0
void* operator_new(unsigned int size);

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>

class SecondaryActionHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1650C;

// FUNCTION: 0x00713640
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetMessage() {
    SecondaryActionHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetMessage;
        SecondaryActionHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        SecondaryActionHandler* p = (SecondaryActionHandler*)mem;
        p->vptr = &DAT_00B1650C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformSecondaryActionOnTargetMessage::GetType::s_guard & 1) == 0) {
        PerformSecondaryActionOnTargetMessage::GetType::s_guard = PerformSecondaryActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformSecondaryActionOnTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&PerformSecondaryActionOnTargetMessage::s_classInfo, (unsigned int)h);
}
