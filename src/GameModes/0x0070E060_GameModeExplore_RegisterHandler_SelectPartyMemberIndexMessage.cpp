// Forward-declare the guard tag alongside the type record. GameMessage's
// record is present in this header, but its guard declaration is missing.
#define s_classInfo s_classInfo; struct GetType
#include "SelectPartyMemberIndexMessage.h"
#undef s_classInfo
struct Messages::GameMessage::GetType { static unsigned int s_guard; };

// Isolate the unused legacy facade, not the registry or its Register ABI.
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"
#undef Messages

// Use the full receiver layout below, rather than the overload-only view.
#define GameModeExplore GameModeExploreHandlerOverloads
#define GameMode GameModeHandlerOverloads
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameMode
#undef GameModeExplore

class GameMode {
public:
    static void* StaticClassInfo();
};
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#define DAOH_GCI_GUARD_T unsigned int
// The layout header lists the registration but omits the typed overload.
#define RegisterHandler_SelectPartyMemberIndexMessage() RegisterHandler_SelectPartyMemberIndexMessage(); bool HandleMessage(const SelectPartyMemberIndexMessage&)
#include "GameModeExplore.h"
#undef RegisterHandler_SelectPartyMemberIndexMessage

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }


inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GameModeExplore, SelectPartyMemberIndexMessage,
    &GameModeExplore::HandleMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(void*);
    *reinterpret_cast<Callback*>(&handlerFn) = &GameModeExplore::ForwardMessageToParty;
}
} }

// FUNCTION: 0x0070E060
void GameModeExplore::RegisterHandler_SelectPartyMemberIndexMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore,
        SelectPartyMemberIndexMessage, &GameModeExplore::HandleMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if (!(SelectPartyMemberIndexMessage::GetType::s_guard & 1)) {
        SelectPartyMemberIndexMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberIndexMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GetClassInfo::s_guard & 1)) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = static_cast<Messages::ClassInfo*>(GameMode::StaticClassInfo());
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo,
        (unsigned int*)&SelectPartyMemberIndexMessage::s_classInfo, (unsigned int)h);
}
