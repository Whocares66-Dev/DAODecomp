#include "SelectNextCharacterMessage.h"
// The registry header also declares an unrelated legacy Messages facade.
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"
#undef Messages
// This header supplies the handler receiver interface, not the mode layout.
#define GameModeController GameModeControllerMessageReceiver
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeController

void* operator_new(unsigned int size);
class GameModeBaseA {
public:
    virtual ~GameModeBaseA();
    int padA[3];
};
class GameModeBaseB {
public:
    virtual ~GameModeBaseB();
    int padB[3];
};
class GameModeController : public GameModeBaseA, public GameModeBaseB {
public:
    char pad0[0xd8 - 0x20];
    bool HandleMessage_SelectNextCharacterMessage(const SelectNextCharacterMessage&);
    void RegisterHandler_SelectNextCharacterMessage();
    static void* StaticClassInfo();
};
typedef Messages::Private::MemberFunctionMessageHandler<GameModeControllerMessageReceiver, SelectNextCharacterMessage, &GameModeControllerMessageReceiver::HandleMessage> SelectNextHandler;
inline Messages::Private::MessageHandler::MessageHandler() {}
// Static initialization guards for SelectNextCharacterMessage and GameMessage.
extern unsigned int DAT_00C33200;
extern unsigned int DAT_00C1D264;

// FUNCTION: 0x00640930
void GameModeController::RegisterHandler_SelectNextCharacterMessage()
{
    SelectNextHandler* h = (SelectNextHandler*)operator_new(0x10);
    if (h != 0) {
        h->SelectNextHandler::MemberFunctionMessageHandler();
        typedef bool (GameModeController::*Method)(const SelectNextCharacterMessage&);
        *(Method*)&h->handlerFn = &GameModeController::HandleMessage_SelectNextCharacterMessage;
    } else {
        h = 0;
    }
    if ((DAT_00C33200 & 1) == 0) {
        DAT_00C33200 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectNextCharacterMessage::s_classInfo, (unsigned int)h);
}
