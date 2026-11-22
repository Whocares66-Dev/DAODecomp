// Candidate for 0x0070DA30 GameModeExplore::RegisterHandler_SelectNextCharacterMessage.
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
// Declare the external initialization guard alongside each class-info record.
#define s_classInfo s_classInfo; struct GetType { static unsigned int s_guard; }
#include "SelectNextCharacterMessage.h"
#undef s_classInfo
// The registry header carries its own legacy STL and Messages facade.
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
#define GameModeExplore HandlerGameModeExplore
#define GameMode HandlerGameMode
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameMode
#undef GameModeExplore

void* operator_new(unsigned int size);
typedef struct SelectNextCharacterMessage::GetType SelectTypeState;
typedef struct Messages::GameMessage::GetType GameTypeState;
class GameMode {
public:
    static int* StaticClassInfo();
};

// This receiver retains its multiple-inheritance layout.
class GameModeExplore : public Messages::MessageReceiver, public Messages::Observer {
public:
    bool ForwardMessageToParty(const SelectNextCharacterMessage& message);
    static int s_classInfo[2];
    class GetClassInfo {
    public:
        static unsigned int s_guard;
    };
    void RegisterHandler_SelectNextCharacterMessage();
};

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCharacterMessage, &GameModeExplore::ForwardMessageToParty> SelectNextHandler;

// FUNCTION: 0x0070DA30
void GameModeExplore::RegisterHandler_SelectNextCharacterMessage()
{
    SelectNextHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        SelectNextHandler* p = (SelectNextHandler*)mem;
        p->SelectNextHandler::MemberFunctionMessageHandler();
        typedef bool (GameModeExplore::*PartyForwarder)(const SelectNextCharacterMessage&);
        *(PartyForwarder*)&p->handlerFn = &GameModeExplore::ForwardMessageToParty;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectTypeState::s_guard & 1) == 0) {
        SelectTypeState::s_guard |= 1;
        if ((GameTypeState::s_guard & 1) == 0) {
            GameTypeState::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo[1] = (int)GameMode::StaticClassInfo();
    }
    ((RegistryDeclarations::MessageRegistry*)this)->Register((unsigned int*)GameModeExplore::s_classInfo, (unsigned int*)&SelectNextCharacterMessage::s_classInfo, (unsigned int)h);
}
