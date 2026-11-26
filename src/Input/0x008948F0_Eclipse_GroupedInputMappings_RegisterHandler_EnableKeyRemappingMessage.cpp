#include "VC8StringOperations.h"
#include <vector>
// Candidate for 0x008948F0 Eclipse::GroupedInputMappings::RegisterHandler_EnableKeyRemappingMessage.
#include "Eclipse/GroupedInputMappings.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "EnableKeyRemappingMessage.h"
#include "Messages/Private/MessageHandler.h"

namespace Messages {
class MessageRegistry {
public:
    void Register(void* info, ClassInfo* cls, void* handler);
};
}
// The verified receiver exposes HandleMessage; the executable names this overload
// HandleMessage_EnableKeyRemappingMessage. Keep its code address explicit.
void FUN_008947F0();
void* FUN_00892790(); // Eclipse::GroupedInputMappings::StaticClassInfo

namespace GameMessageType {
struct GetType { static unsigned int s_guard; };
}
namespace Eclipse {
class GroupedInputMappingsRegistration : public GroupedInputMappings {
public:
    void RegisterHandler_EnableKeyRemappingMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<>
inline MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, EnableKeyRemappingMessage,
    &Eclipse::GroupedInputMappings::HandleMessage>::MemberFunctionMessageHandler()
{
}
} }

struct MemberPtrPair { void* fn; int adj; };
__forceinline MemberPtrPair MakePair(void* f)
{
    MemberPtrPair p; p.fn = f; p.adj = 0; return p;
}
typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings,
    EnableKeyRemappingMessage, &Eclipse::GroupedInputMappings::HandleMessage> Handler;
struct InitializedHandler {
    Handler value;
    InitializedHandler(MemberPtrPair p) throw() {
        *reinterpret_cast<MemberPtrPair*>(&value.handlerFn) = p;
    }
};

// FUNCTION: 0x008948F0
void Eclipse::GroupedInputMappingsRegistration::RegisterHandler_EnableKeyRemappingMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings,
        EnableKeyRemappingMessage, &Eclipse::GroupedInputMappings::HandleMessage> Handler;
    InitializedHandler* h = new InitializedHandler(MakePair((void*)FUN_008947F0));
    if ((EnableKeyRemappingMessage::GetType::s_guard & 1) == 0) {
        EnableKeyRemappingMessage::GetType::s_guard |= 1;
        if ((GameMessageType::GetType::s_guard & 1) == 0) {
            GameMessageType::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EnableKeyRemappingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(FUN_00892790(), &EnableKeyRemappingMessage::s_classInfo, h);
}

