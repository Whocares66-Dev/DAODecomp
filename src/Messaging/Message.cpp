// The original translation unit of the object 0x004D1FC0..0x004D2480 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Messages/Message.h"
#include "ECBase/ECString.h"
#include "MessageRegistry.h"
#include "Messages/InputStringDataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/PostedMessage.h"
#include <hash_map>

// Preserve the calls made by the executable's VC8 hash_map subscript.
template __declspec(noinline) MessageFactoryEntries::iterator MessageFactoryEntries::_Mybase::lower_bound(
    const unsigned int &);
template __declspec(noinline) std::pair<MessageFactoryEntries::iterator, bool> MessageFactoryEntries::_Mybase::insert(
    const MessageFactoryEntries::value_type &);

// From src/Messaging/0x004D1FC0_Messages_EnsureMessageSuffix.cpp
namespace Messages
{
// FUNCTION: 0x004D1FC0
ECBase::ECString EnsureMessageSuffix(const ECBase::ECString &name)
{
    ECBase::ECString result(name);
    if (result.Right(7) != L"Message")
    {
        result.append(L"Message");
    }
    return result;
}
} // namespace Messages

// From src/Messaging/0x004D2070_Messages_Message_Message.cpp
// FUNCTION: 0x004D2070
Messages::Message::Message()
{
    ++s_instanceCount;
}

// From src/Messaging/0x004D2080_Messages_Message_Message_copy.cpp
// FUNCTION: 0x004D2080
Messages::Message::Message(const Message &other)
{
    ++s_instanceCount;
}

// From src/Messaging/0x004D20A0_Messages_Message_Message.cpp
// FUNCTION: 0x004D20A0
Messages::Message::~Message()
{
    --s_instanceCount;
}

// FUNCTION: 0x004D20B0
void *Messages::Message::GetType()
{
    return &s_classInfo;
}

void Messages::Message::InitType()
{
}

void Messages::Message::vf0C()
{
}

void Messages::Message::Read(void *stream)
{
}

int Messages::Message::s_instanceCount;

// From src/Messaging/0x004D20C0_Messages_Send.cpp
// FUNCTION: 0x004D20C0
bool Messages::Send(Message *message, MessageReceiver *receiver)
{
    if (receiver != 0)
        return MessageRegistry::Get()->Dispatch(receiver, message);
    return false;
}

namespace Messages
{
void Post(void *message, void *receiver);
}

// FUNCTION: 0x004D20E0
void Messages::Post(void *message, void *receiver)
{
    PostedMessage m(static_cast<MessageReceiver *>(receiver), static_cast<Message *>(message));
    MessageRegistry::Get()->Post(m);
}

// FUNCTION: 0x004D22B0
Messages::Message *MessageFactoryRegistry::CreateByHash(unsigned int hash)
{
    MessageFactoryEntries::iterator it = entries.find(hash);
    if (it != entries.end())
    {
        return it->second.create();
    }
    return 0;
}

// FUNCTION: 0x004D2320
Messages::Message *Messages::FromText(const ECBase::ECString &text)
{
    InputStringDataStream stream;
    stream.SetText(text);
    ECBase::ECString name;
    DataStream *input = &stream;
    input->ReadString(&name);
    name = EnsureMessageSuffix(name);
    MessageFactoryRegistry *factory = MessageFactoryRegistry::Get();
    unsigned int hash = Crc32Wide(name.c_str(), name.size());
    Message *result = factory->CreateByHash(hash);
    if (result != 0)
    {
        result->Read(&stream);
    }
    return result;
}
