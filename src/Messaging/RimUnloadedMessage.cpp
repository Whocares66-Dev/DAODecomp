#include "../../include/RimUnloadedMessage.h"
#include "VC8StringOperations.h"

__forceinline RimUnloadedMessage::NameStorage::NameStorage() {
    reinterpret_cast<VC8WideString*>(storage)->std::basic_string<wchar_t>::basic_string();
}
__forceinline RimUnloadedMessage::NameStorage::NameStorage(const NameStorage& other) {
    reinterpret_cast<VC8WideString*>(storage)->std::basic_string<wchar_t>::basic_string(
        *reinterpret_cast<const VC8WideString*>(other.storage));
}
__forceinline RimUnloadedMessage::NameStorage::NameStorage(const VC8WideString& name) {
    reinterpret_cast<VC8WideString*>(storage)->std::basic_string<wchar_t>::basic_string(name);
}
__forceinline RimUnloadedMessage::NameStorage::~NameStorage() {
    reinterpret_cast<VC8WideString*>(storage)->~basic_string();
}

// From src/Messaging/0x004E4270_RimUnloadedMessage_GetType.cpp
// FUNCTION: 0x004E4270
void * RimUnloadedMessage::GetType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0) {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774B10_RimUnloadedMessage_RimUnloadedMessage.cpp
// FUNCTION: 0x00774B10
RimUnloadedMessage::RimUnloadedMessage()
{
}

// From src/Messaging/0x00774B70_RimUnloadedMessage_InitType.cpp
// FUNCTION: 0x00774B70
void * RimUnloadedMessage::InitType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0) {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00774BD0_RimUnloadedMessage_RimUnloadedMessage_constRimUnloadedMessage.cpp
// FUNCTION: 0x00774BD0
RimUnloadedMessage::RimUnloadedMessage(const RimUnloadedMessage& other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x00778F50_RimUnloadedMessage_Create.cpp
// FUNCTION: 0x00778F50
void * RimUnloadedMessage::Create()
{
    return new RimUnloadedMessage();
}

// From src/Messaging/0x0077E500_RimUnloadedMessage_Clone.cpp
// FUNCTION: 0x0077E500
void * RimUnloadedMessage::Clone()
{
    return new RimUnloadedMessage(*this);
}

// From src/Messaging/0x0077E570_RimUnloadedMessage_GetName.cpp
// FUNCTION: 0x0077E570
void * RimUnloadedMessage::GetName()
{
    static std::wstring s_name(L"RimUnloadedMessage");
    return &s_name;
}

// From src/Messaging/0x00A58390_RimUnloadedMessage_RimUnloadedMessage_FromName.cpp
// FUNCTION: 0x00A58390
RimUnloadedMessage::RimUnloadedMessage(const VC8WideString& n)
    : name(n)
{
}

