#include "Eclipse/GroupedInputMappings.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "EnableKeyRemappingMessage.h"
#include "DisableKeyRemappingMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "RawInputMessage.h"
#include "MessageRegistry.h"

extern Eclipse::GroupedInputMappings *g_groupedInputMappings;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

// FUNCTION: 0x00892790
DAO_IMPLEMENT_CLASS_INFO(Eclipse::GroupedInputMappings, SmartData::SmartObject::StaticClassInfo())

namespace
{
template <class Method> struct HandlerPointer
{
    Method function;
    int adjustment;
};

template <class Method> __forceinline void SetHandler(Messages::Private::MessageHandler &handler, Method method)
{
    typedef bool (Messages::Private::Target::*TargetMethod)(void *);
    union {
        Method source;
        HandlerPointer<TargetMethod> target;
    } pointer;
    pointer.source = method;
    *reinterpret_cast<HandlerPointer<TargetMethod> *>(&handler.handlerFn) = pointer.target;
}
} // namespace

typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, EnableKeyRemappingMessage,
                                                        &Eclipse::GroupedInputMappings::HandleMessage>
    EnableHandler;
typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, DisableKeyRemappingMessage,
                                                        &Eclipse::GroupedInputMappings::HandleMessage>
    DisableHandler;
typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, RawInputMessage,
                                                        &Eclipse::GroupedInputMappings::HandleMessage>
    RawHandler;

template <> inline EnableHandler::MemberFunctionMessageHandler()
{
    SetHandler(*this, &Eclipse::GroupedInputMappings::HandleMessage_EnableKeyRemappingMessage);
}

template <> inline DisableHandler::MemberFunctionMessageHandler()
{
    SetHandler(*this, &Eclipse::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage);
}

template <> inline RawHandler::MemberFunctionMessageHandler()
{
    SetHandler(*this, &Eclipse::GroupedInputMappings::HandleRawInput);
}

// FUNCTION: 0x008948F0
void Eclipse::GroupedInputMappings::RegisterHandler_EnableKeyRemappingMessage()
{
    EnableHandler *handler = new EnableHandler();
    if ((EnableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        EnableKeyRemappingMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EnableKeyRemappingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&EnableKeyRemappingMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00894970
void Eclipse::GroupedInputMappings::RegisterHandler_DisableKeyRemappingMessage()
{
    DisableHandler *handler = new DisableHandler();
    if ((DisableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        DisableKeyRemappingMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisableKeyRemappingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&DisableKeyRemappingMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00895090
void Eclipse::GroupedInputMappings::RegisterHandler_RawInputMessage()
{
    RawHandler *handler = new RawHandler();
    if ((RawInputMessage::GetType::s_guard & 1) == 0)
    {
        RawInputMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RawInputMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(reinterpret_cast<unsigned int *>(StaticClassInfo()),
                                                        reinterpret_cast<unsigned int *>(&RawInputMessage::s_classInfo),
                                                        reinterpret_cast<unsigned int>(handler));
}

// From src/Input/0x00895DC0_Eclipse_GroupedInputMappings_Get.cpp
// FUNCTION: 0x00895DC0
Eclipse::GroupedInputMappings *Eclipse::GroupedInputMappings::Get()
{
    if (g_groupedInputMappings == 0)
    {
        g_groupedInputMappings = new GroupedInputMappings();
    }
    return g_groupedInputMappings;
}
