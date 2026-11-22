// Candidate for 0x007189D0 GameModeGUI::RegisterHandler_FindAbilityChainsMessage.

// The registry header uses this legacy name for its send facade.
#include "FindAbilityChainsMessage.h"  // verified class header (tools/adopt.py)
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
// The receiver declarations in this header contain only HandleMessage overloads.
#define GameMode GameModeMessageOverloads
#define GameModeGUI GameModeGUIMessageOverloads
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GameModeGUI
#undef GameMode
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

typedef Messages::ClassInfo ClassInfo;

extern unsigned int DAT_00C36278; // FindAbilityChainsMessage type initialization guard
extern unsigned int DAT_00C1D264; // Messages::GameMessage type initialization guard

inline Messages::Private::MessageHandler::MessageHandler() {}

class GameMode : public GameModeMessageOverloads {
public:
    static void* StaticClassInfo();
};

class GameModeGUI : public GameMode, public GameModeGUIMessageOverloads {
public:
    using GameModeGUIMessageOverloads::HandleMessage;
    bool HandleMessage(const FindAbilityChainsMessage& message);
    bool HandleMessage_FindAbilityChainsMessage(const FindAbilityChainsMessage& message);
    void RegisterHandler_FindAbilityChainsMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x007189D0
void GameModeGUI::RegisterHandler_FindAbilityChainsMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, FindAbilityChainsMessage, &GameModeGUI::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        typedef bool (Messages::Private::Target::*HandlerMethod)(void*);
        struct Binding {
            HandlerMethod method;
            int adjust;
        };
        bool (GameModeGUI::*pm)(const FindAbilityChainsMessage&) =
            &GameModeGUI::HandleMessage_FindAbilityChainsMessage;
        Binding binding;
        binding.method = *reinterpret_cast<HandlerMethod*>(&pm);
        binding.adjust = 0;
        *reinterpret_cast<Binding*>(&p->handlerFn) = binding;
        h = p;
    } else {
        h = 0;
    }
    if ((DAT_00C36278 & 1) == 0) {
        DAT_00C36278 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&FindAbilityChainsMessage::s_classInfo, (unsigned int)h);
}
