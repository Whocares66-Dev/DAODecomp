#include "DisplayInformationDialogMessage.h"
#include "Messages/MessageObserver.h"

// These legacy headers each provide a different observer or receiver layout.
namespace LegacyObserver {
#include "Messages/Observer.h"
}
namespace LegacyReceiver {
#include "Messages/MessageReceiver.h"
}

// Keep the registry's local vector implementation and sender facade distinct.
#define std RegistryContainers
#define Messages RegistrySender
#include "MessageRegistry.h"
#undef Messages
#undef std

#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared,
    DisplayInformationDialogMessage, &PRCGUIShared::HandleMessage> DialogHandler;

namespace Registration {
class PRCGUIShared : public ::PRCGUIShared {
public:
    bool HandleMessage_DisplayInformationDialogMessage(const DisplayInformationDialogMessage& message);
    static unsigned int* StaticClassInfo();
    void RegisterHandler_DisplayInformationDialogMessage();
};
}

template<> inline DialogHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::PRCGUIShared::*Method)(const DisplayInformationDialogMessage&);
    *reinterpret_cast<Method*>(&handlerFn) = &Registration::PRCGUIShared::HandleMessage_DisplayInformationDialogMessage;
}

// FUNCTION: 0x004B3D70
void Registration::PRCGUIShared::RegisterHandler_DisplayInformationDialogMessage()
{
    DialogHandler* h = new DialogHandler();
    if ((DisplayInformationDialogMessage::GetType::s_guard & 1) == 0) {
        DisplayInformationDialogMessage::GetType::s_guard |= 1;
        DisplayInformationDialogMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&DisplayInformationDialogMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
