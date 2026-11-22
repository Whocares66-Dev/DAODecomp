#include "Messages/MessageReceiver.h"
// The observer header owns a separate receiver declaration.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
// Keep the registry's legacy STL and sender declarations distinct.
#define allocator RegistryAllocator
#define vector RegistryVector
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef vector
#undef allocator
#define wstring MessageWideString
#include "BuyDownloadMessage.h"
#undef wstring
#define PRCGUIShared PRCGUISharedHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PRCGUIShared

void* __cdecl operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace SmartData {
class AttrA {
public:
    virtual void* GetOwner();
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
};
class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    int unk8;
};
class SmartObject : public Messages::MessageObserver, public Attribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}
class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    bool HandleMessage_BuyDownloadMessage(const BuyDownloadMessage& message);
    void RegisterHandler_BuyDownloadMessage();
    static void* StaticClassInfo();
};

// FUNCTION: 0x004B46A0
void PRCGUIShared::RegisterHandler_BuyDownloadMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, BuyDownloadMessage,
        &PRCGUIShared::HandleMessage_BuyDownloadMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        *(bool (PRCGUIShared::**)(const BuyDownloadMessage&))(&h->handlerFn) = &PRCGUIShared::HandleMessage_BuyDownloadMessage;
    } else {
        h = 0;
    }
    if ((BuyDownloadMessage::GetType::s_guard & 1) == 0) {
        BuyDownloadMessage::GetType::s_guard |= 1;
        BuyDownloadMessage::s_classInfo.parent = (ClassInfo*)&Messages::Message::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&BuyDownloadMessage::s_classInfo, (unsigned int)h);
}

