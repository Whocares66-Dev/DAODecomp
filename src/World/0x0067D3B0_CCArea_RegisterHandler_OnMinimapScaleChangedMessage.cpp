#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "OnMinimapScaleChangedMessage.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages {
class MessageRegistry {
public:
    void Register(void* ci, void* classInfo, void* handler);
};
}

namespace Registration {
class CCArea : public ::CCArea {
public:
    static void* GetClassInfo();
    bool HandleMessage_OnMinimapScaleChangedMessage(const OnMinimapScaleChangedMessage& msg);
    void RegisterHandler_OnMinimapScaleChangedMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<Registration::CCArea, OnMinimapScaleChangedMessage,
    &Registration::CCArea::HandleMessage_OnMinimapScaleChangedMessage> MinimapScaleHandler;

// Name the executable's shared handler vtable without emitting a new one.
namespace RegistrationMetadata { namespace Messages { namespace Private {
template<class Receiver, class MessageType, bool (Receiver::*Handler)(const MessageType&)>
struct MemberFunctionMessageHandler {
    static void* vftable[];
};
} } }
typedef RegistrationMetadata::Messages::Private::MemberFunctionMessageHandler<Registration::CCArea,
    OnMinimapScaleChangedMessage, &Registration::CCArea::HandleMessage_OnMinimapScaleChangedMessage> HandlerMetadata;

struct MinimapScaleHandlerStorage {
    void** vtable;
    int unk4;
    bool (Registration::CCArea::*method)(const OnMinimapScaleChangedMessage&);
    MinimapScaleHandlerStorage() : vtable(HandlerMetadata::vftable),
        method(&Registration::CCArea::HandleMessage_OnMinimapScaleChangedMessage) {}
};

// FUNCTION: 0x0067D3B0
void Registration::CCArea::RegisterHandler_OnMinimapScaleChangedMessage()
{
    MinimapScaleHandler* h = reinterpret_cast<MinimapScaleHandler*>(new MinimapScaleHandlerStorage);
    if ((OnMinimapScaleChangedMessage::GetType::s_guard & 1) == 0) {
        OnMinimapScaleChangedMessage::GetType::s_guard |= 1;
        OnMinimapScaleChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(GetClassInfo(), &OnMinimapScaleChangedMessage::s_classInfo, h);
}
