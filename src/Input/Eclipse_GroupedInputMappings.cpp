#include "VC8StringOperations.h"
#include <vector>
#include "Eclipse/GroupedInputMappings.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "EnableKeyRemappingMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "RawInputMessage.h" // verified class header (tools/adopt.py)
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include "Messages/Private/MemberFunctionMessageHandler.h" // verified class header (tools/adopt.py)

extern Eclipse::GroupedInputMappings* g_groupedInputMappings;

inline Messages::Private::MessageHandler::MessageHandler() { }

// From src/Input/0x008948F0_Eclipse_GroupedInputMappings_RegisterHandler_EnableKeyRemappingMessage.cpp
namespace Messages
{
class MessageRegistry
{
public:
    void Register(void* info, ClassInfo* cls, void* handler);
};
}
// The verified receiver exposes HandleMessage; the executable names this overload
// HandleMessage_EnableKeyRemappingMessage. Keep its code address explicit.
void FUN_008947F0();
void* FUN_00892790(); // Eclipse::GroupedInputMappings::StaticClassInfo

namespace GameMessageType
{
struct GetType {
    static unsigned int s_guard;
};
}
namespace Eclipse
{
class GroupedInputMappingsRegistration : public GroupedInputMappings
{
public:
    void RegisterHandler_EnableKeyRemappingMessage();
};
}

namespace Messages
{
namespace Private
{
    template <>
    inline MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, EnableKeyRemappingMessage,
        &Eclipse::GroupedInputMappings::HandleMessage>::MemberFunctionMessageHandler()
    {
    }
}
}

struct MemberPtrPair {
    void* fn;
    int adj;
};
__forceinline MemberPtrPair MakePair(void* f)
{
    MemberPtrPair p;
    p.fn = f;
    p.adj = 0;
    return p;
}
typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, EnableKeyRemappingMessage,
    &Eclipse::GroupedInputMappings::HandleMessage>
    Handler;
struct InitializedHandler {
    Handler value;
    InitializedHandler(MemberPtrPair p) throw() { *reinterpret_cast<MemberPtrPair*>(&value.handlerFn) = p; }
};

// FUNCTION: 0x008948F0
void Eclipse::GroupedInputMappingsRegistration::RegisterHandler_EnableKeyRemappingMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, EnableKeyRemappingMessage,
        &Eclipse::GroupedInputMappings::HandleMessage>
        Handler;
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

// From src/Input/0x00895090_Eclipse_GroupedInputMappings_RegisterHandler_RawInputMessage.cpp
namespace Eclipse
{
namespace Registration
{
    class GroupedInputMappings : public Eclipse::GroupedInputMappings
    {
    public:
        static void* StaticClassInfo();
        bool HandleRawInput(const RawInputMessage& message);
        void RegisterHandler_RawInputMessage();
    };
}
}

struct InputMemberPointer {
    bool (Messages::Private::Target::*function)(void*);
    int adjustment;
};

template <>
inline Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, RawInputMessage,
    &Eclipse::GroupedInputMappings::HandleMessage>::MemberFunctionMessageHandler()
{
    union {
        bool (Eclipse::Registration::GroupedInputMappings::*member)(const RawInputMessage&);
        InputMemberPointer parts;
    } pointer;
    pointer.member = &Eclipse::Registration::GroupedInputMappings::HandleRawInput;
    *reinterpret_cast<InputMemberPointer*>(&handlerFn) = pointer.parts;
}

// FUNCTION: 0x00895090
void Eclipse::Registration::GroupedInputMappings::RegisterHandler_RawInputMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, RawInputMessage,
        &Eclipse::GroupedInputMappings::HandleMessage>
        Handler_0x00895090;
    Handler_0x00895090* h = new Handler_0x00895090();
    if (!(RawInputMessage::GetType::s_guard & 1)) {
        RawInputMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RawInputMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((::MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&RawInputMessage::s_classInfo, (unsigned int)h);
}

// From src/Input/0x00895DC0_Eclipse_GroupedInputMappings_Get.cpp
// FUNCTION: 0x00895DC0
Eclipse::GroupedInputMappings* Eclipse::GroupedInputMappings::Get()
{
    if (g_groupedInputMappings == 0) {
        g_groupedInputMappings = new GroupedInputMappings();
    }
    return g_groupedInputMappings;
}
