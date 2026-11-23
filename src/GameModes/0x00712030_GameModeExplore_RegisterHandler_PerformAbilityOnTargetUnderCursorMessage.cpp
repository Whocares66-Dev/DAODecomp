// Candidate for 0x00712030 GameModeExplore::RegisterHandler_PerformAbilityOnTargetUnderCursorMessage.

#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
// Supply the omitted GameMessage function-static guard declaration. Only
// static declarations are added; the verified instance layout is unchanged.
#define DAOH_INFO_0 s_classInfo
#define DAOH_INFO_1 s_classInfo; struct GetType { static int s_guard; }
#define DAOH_INFO_2 s_classInfo
#define DAOH_INFO_JOIN_(n) DAOH_INFO_##n
#define DAOH_INFO_JOIN(n) DAOH_INFO_JOIN_(n)
#define s_classInfo DAOH_INFO_JOIN(__COUNTER__)
#include "PerformAbilityOnTargetUnderCursorMessage.h"
#undef s_classInfo
#undef DAOH_INFO_JOIN
#undef DAOH_INFO_JOIN_
#undef DAOH_INFO_0
#undef DAOH_INFO_1
#undef DAOH_INFO_2

void* operator_new(unsigned int size);

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>

struct HandlerBinding {
    bool (Messages::Private::Target::*function)(void*);
    int adjust;
};

extern int DAT_00B164D0;

// FUNCTION: 0x00712030
void GameModeExplore::RegisterHandler_PerformAbilityOnTargetUnderCursorMessage() {
    Messages::Private::MessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformAbilityOnTargetUnderCursorMessage;
        HandlerBinding binding;
        binding.function = reinterpret_cast<bool (Messages::Private::Target::*)(void*)>(pm);
        binding.adjust = 0;
        Messages::Private::MessageHandler* p = static_cast<Messages::Private::MessageHandler*>(mem);
        *reinterpret_cast<int**>(p) = &DAT_00B164D0;
        *reinterpret_cast<HandlerBinding*>(&p->handlerFn) = binding;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard = PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&PerformAbilityOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}
