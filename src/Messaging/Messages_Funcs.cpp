#include "Messages/GFxValueDataStream.h"
#include "ECBase/ECString.h"
#include "MessageRegistry.h"
#include <istream>
#include "IdMap.h"
#include "Messages/InputStringDataStream.h"
#include "Messages/Message.h"
#include "Messages/MessageFactoryRegistry.h"
#include "StringMap.h"
#include "Messages/PostedMessage.h"
#include "SmartData/TokenManager.h"
#include "SmartData/IAttribute.h"
#include <deque>

// Preserve the calls made by the executable's VC8 hash_map subscript.
template __declspec(noinline) MessageFactoryEntries::iterator MessageFactoryEntries::_Mybase::lower_bound(
    const unsigned int &);
template __declspec(noinline) std::pair<MessageFactoryEntries::iterator, bool> MessageFactoryEntries::_Mybase::insert(
    const MessageFactoryEntries::value_type &);

// FUNCTION: 0x00488AC0 stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>::operator[]
template __declspec(noinline) Messages::MessageFactoryEntry &MessageFactoryEntries::operator[](const unsigned int &);

namespace Messages
{
ECBase::ECString EnsureMessageSuffix(const ECBase::ECString &name);
Message *FromText(const ECBase::ECString &text);
MessageFactoryRegistry *GetBindingTextRegistry();
Message *FromBindingText(const ECBase::ECString &text);
void RegisterMessageName(int typeId, const ECBase::ECString &name);
} // namespace Messages

extern IdMap<ECBase::ECString> g_messageNamesById;
extern StringMap<unsigned int, ECBase::ECString> g_messageIdsByName;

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

// From src/Messaging/0x004D20C0_Messages_Send.cpp
// FUNCTION: 0x004D20C0
bool Messages::Send(Message *message, MessageReceiver *receiver)
{
    if (receiver != 0)
        return MessageRegistry::Get()->Dispatch(receiver, message);
    return false;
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

// From src/Messaging/0x004EDC90_Messages_StreamReadInt2.cpp
namespace Messages
{
// FUNCTION: 0x004EDC90
void *StreamReadInt2(std::wistream *stream, int *value)
{
    *stream >> *value;
    *stream >> value[1];
    return stream;
}
} // namespace Messages

// From src/Messaging/0x004EDCC0_Messages_StreamReadInt4.cpp
namespace Messages
{
// FUNCTION: 0x004EDCC0
void *StreamReadInt4(std::wistream *stream, int *values)
{
    *stream >> values[0];
    *stream >> values[1];
    *stream >> values[2];
    *stream >> values[3];
    return stream;
}
} // namespace Messages

// From src/Messaging/0x004EDD30_Messages_StreamReadFloat4.cpp
namespace Messages
{
// FUNCTION: 0x004EDD30
void *StreamReadFloat4(std::wistream *stream, float *value)
{
    *stream >> value[0];
    *stream >> value[1];
    *stream >> value[2];
    *stream >> value[3];
    return stream;
}
} // namespace Messages

namespace Messages
{
// FUNCTION: 0x00524D40
Message *FromGFxValues(const ECBase::ECString &name, void *values, unsigned int count)
{
    GFxValueDataStream stream;
    stream.SetValues(values, count);
    ECBase::ECString fullName = EnsureMessageSuffix(name);
    MessageFactoryRegistry *factory = MessageFactoryRegistry::Get();
    const wchar_t *text = fullName.c_str();
    unsigned int hash = Crc32Wide(text, fullName.size());
    Message *message = factory->CreateByHash(hash);
    if (message != 0)
        message->Read(&stream);
    return message;
}
} // namespace Messages

// FUNCTION: 0x00613A30
MessageFactoryRegistry *Messages::GetBindingTextRegistry()
{
    static MessageFactoryRegistry s_registry;
    return &s_registry;
}

// FUNCTION: 0x007957D0
Messages::Message *Messages::FromBindingText(const ECBase::ECString &text)
{
    InputStringDataStream stream;
    stream.SetText(text);
    ECBase::ECString name;
    DataStream *input = &stream;
    input->ReadString(&name);
    name = EnsureMessageSuffix(name);
    MessageFactoryRegistry *factory = GetBindingTextRegistry();
    const wchar_t *content = name.c_str();
    unsigned int hash = Crc32Wide(content, name.size());
    Message *result = factory->CreateByHash(hash);
    if (result != 0)
    {
        result->Read(&stream);
    }
    return result;
}

// FUNCTION: 0x00A37E10
void Messages::RegisterMessageName(int typeId, const ECBase::ECString &name)
{
    unsigned int *id = reinterpret_cast<unsigned int *>(&typeId);
    g_messageNamesById.Insert(id, name);
    g_messageIdsByName.Insert(name, *id);
}

// From src/Messaging/0x004D20E0_Messages_Post.cpp
// out of line in the exe
template <> void std::deque<Messages::PostedMessage>::push_back(const Messages::PostedMessage &);

namespace Messages
{
// A posted message built in place from its receiver and message: no clone on
// construction, the message deleted (vftable slot 4) when it dies.
struct ScopedPostedMessage
{
    unsigned storage[sizeof(PostedMessage) / sizeof(unsigned)];
    ScopedPostedMessage(void *r, void *m)
    {
        PostedMessage &value = *(PostedMessage *)storage;
        value.receiver = static_cast<MessageReceiver *>(r);
        value.message = static_cast<Message *>(m);
    }
    ~ScopedPostedMessage()
    {
        Message *message = ((PostedMessage *)storage)->message;
        if (message)
            delete message;
    }
    const PostedMessage &value() const
    {
        return *(const PostedMessage *)storage;
    }
};

void Post(void *message, void *receiver);
} // namespace Messages

// FUNCTION: 0x004D20E0
void Messages::Post(void *message, void *receiver)
{
    ScopedPostedMessage m(receiver, message);
    reinterpret_cast<std::deque<PostedMessage> *>(MessageRegistry::Get())->push_back(m.value());
}

// From src/Messaging/0x00524BE0_Messages_FromCallbackText.cpp
namespace Messages
{
// "Receiver.Path MessageName args": the receiver the token path names and the
// message the rest of the text builds.
ScopedPostedMessage FromCallbackText(const ECBase::ECString &text);
} // namespace Messages

// FUNCTION: 0x00524BE0
Messages::ScopedPostedMessage Messages::FromCallbackText(const ECBase::ECString &text)
{
    ECBase::ECString head = text.CheckedSubstring(0, text.find_first_of(L" ", 0));
    unsigned int dot = head.find_last_of(L".", 0xffffffff);
    ECBase::ECString name = head.CheckedSubstring(0, dot);
    ECBase::ECString rest = text.CheckedSubstring(dot + 1, 0xffffffff);
    SmartData::IAttribute *token = SmartData::TokenManager::Get()->Find(name, 0);
    if (token)
    {
        void *receiver = token->GetOwner();
        if (receiver)
        {
            Message *message = FromText(rest);
            if (message)
                return ScopedPostedMessage(receiver, message);
        }
    }
    return ScopedPostedMessage(0, 0);
}
