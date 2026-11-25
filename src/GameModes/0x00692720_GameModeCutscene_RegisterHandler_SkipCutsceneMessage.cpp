// Candidate for 0x00692720 GameModeCutscene::RegisterHandler_SkipCutsceneMessage.
#include "SkipCutsceneMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* owner, ClassInfo* type, void* handler);
};
}

// Registration metadata is separate from the receiver interface.
namespace RegistrationMetadata {
namespace Messages { namespace GameMessage { struct GetType { static unsigned int s_guard; }; } }
namespace GameModeCutscene {
    struct StaticClassInfo { static unsigned int s_guard; };
    extern ::Messages::ClassInfo s_classInfo;
    bool HandleMessage_SkipCutsceneMessage(const ::SkipCutsceneMessage&);
}
namespace GameMode { ::Messages::ClassInfo* StaticClassInfo(); }
}
#define GameMessage_GetType_guard RegistrationMetadata::Messages::GameMessage::GetType::s_guard
#define GameModeCutscene_GetClassInfo_guard RegistrationMetadata::GameModeCutscene::StaticClassInfo::s_guard
#define GameModeCutscene_classInfo RegistrationMetadata::GameModeCutscene::s_classInfo
#define GameMode_StaticClassInfo RegistrationMetadata::GameMode::StaticClassInfo

class GameModeCutsceneRegistration : public GameModeCutscene {
public:
    void RegisterHandler_SkipCutsceneMessage();
};

namespace RegistrationMetadata { namespace Messages { namespace Private {
template<class Receiver, class MessageType, bool (Receiver::*Handler)(const MessageType&)>
struct MemberFunctionMessageHandler {
    static void* vftable[];
};
} } }
typedef RegistrationMetadata::Messages::Private::MemberFunctionMessageHandler<GameModeCutscene, SkipCutsceneMessage, &GameModeCutscene::HandleMessage> HandlerMetadata;
namespace RegistrationMetadata { namespace Receiver {
class GameModeCutscene {
public:
    bool HandleMessage_SkipCutsceneMessage(const ::SkipCutsceneMessage&);
};
} }
struct SkipCutsceneHandlerStorage {
    void** vtable;
    bool (RegistrationMetadata::Receiver::GameModeCutscene::*fn)(const SkipCutsceneMessage&);
    SkipCutsceneHandlerStorage() : vtable(HandlerMetadata::vftable), fn(&RegistrationMetadata::Receiver::GameModeCutscene::HandleMessage_SkipCutsceneMessage) {}
};

// FUNCTION: 0x00692720
void GameModeCutsceneRegistration::RegisterHandler_SkipCutsceneMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeCutscene, SkipCutsceneMessage, &GameModeCutscene::HandleMessage> Handler;
    Handler* h = reinterpret_cast<Handler*>(new SkipCutsceneHandlerStorage);
    if (!(SkipCutsceneMessage::GetType::s_guard & 1)) {
        SkipCutsceneMessage::GetType::s_guard |= 1;
        if (!(GameMessage_GetType_guard & 1)) {
            GameMessage_GetType_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipCutsceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GameModeCutscene_GetClassInfo_guard & 1)) {
        GameModeCutscene_GetClassInfo_guard |= 1;
        GameModeCutscene_classInfo.parent = GameMode_StaticClassInfo();
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(&GameModeCutscene_classInfo, &SkipCutsceneMessage::s_classInfo, h);
}
