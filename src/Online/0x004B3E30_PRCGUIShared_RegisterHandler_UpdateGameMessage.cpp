#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <vector>
// Keep the legacy observer container and the consolidated observer distinct.
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "UpdateGameMessage.h"
#include "Messages/Private/MessageHandler.h"
#define PRCGUIShared PRCGUISharedHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PRCGUIShared

extern unsigned int DAT_00C2B418;
extern void* DAT_00BF3FB8;
extern char DAT_00BF3FB4[];
inline Messages::Private::MessageHandler::MessageHandler() {}



class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    static void* StaticClassInfo();
    bool HandleMessage_UpdateGameMessage(const UpdateGameMessage& message);
    void RegisterHandler_UpdateGameMessage();
};

// FUNCTION: 0x004B3E30
void PRCGUIShared::RegisterHandler_UpdateGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, UpdateGameMessage,
        &PRCGUIShared::HandleMessage_UpdateGameMessage> Handler;
    Handler* h = (Handler*)::operator new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        *(bool (PRCGUIShared::**)(const UpdateGameMessage&))(&h->handlerFn) = &PRCGUIShared::HandleMessage_UpdateGameMessage;
    } else {
        h = 0;
    }
    if ((DAT_00C2B418 & 1) == 0) {
        DAT_00C2B418 |= 1;
        DAT_00BF3FB8 = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)DAT_00BF3FB4, (unsigned int)h);
}
