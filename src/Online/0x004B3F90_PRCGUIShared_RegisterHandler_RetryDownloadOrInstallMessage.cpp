#include "RetryDownloadOrInstallMessage.h"
#include "Messages/MessageObserver.h"
#include "Messages/Private/MessageHandler.h"

// The standalone observer and receiver headers describe earlier class layouts.
namespace Standalone {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
}

// Keep the registry's local STL declarations and Messages facade private.
#define std RegistryContainers
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#undef std

namespace SmartData {
class AttrA { public: virtual void* GetOwner(); virtual ~AttrA(); };
class AttrB { public: virtual ~AttrB(); };
class Attribute : public AttrA, public AttrB { public: virtual ~Attribute(); int unk8; };
class SmartObject : public Messages::MessageObserver, public Attribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

// Complete the header's overload-only PRCGUIShared declaration for registration.
#define PRCGUIShared PRCGUIShared : public SmartData::SmartObject
#define HandleMessage(args) HandleMessage(args); \
    __if_exists(SmartObject) { \
        __if_not_exists(StaticClassInfo) { \
            bool HandleMessage_RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage&); \
            static unsigned int* StaticClassInfo(); \
            void RegisterHandler_RetryDownloadOrInstallMessage(); \
        } \
    }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PRCGUIShared
#undef HandleMessage

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

// FUNCTION: 0x004B3F90
void PRCGUIShared::RegisterHandler_RetryDownloadOrInstallMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared,
        RetryDownloadOrInstallMessage, &PRCGUIShared::HandleMessage> RetryHandler;
    void* mem = operator_new(sizeof(RetryHandler));
    RetryHandler* h;
    if (mem != 0) {
        typedef bool (PRCGUIShared::*Handler)(const RetryDownloadOrInstallMessage&);
        Handler fn = &PRCGUIShared::HandleMessage_RetryDownloadOrInstallMessage;
        h = new (mem) RetryHandler();
        memcpy(&h->handlerFn, &fn, sizeof(fn));
    } else {
        h = 0;
    }
    if ((RetryDownloadOrInstallMessage::GetType::s_guard & 1) == 0) {
        RetryDownloadOrInstallMessage::GetType::s_guard |= 1;
        RetryDownloadOrInstallMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&RetryDownloadOrInstallMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
