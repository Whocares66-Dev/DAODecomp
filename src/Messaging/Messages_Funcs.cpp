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
} // namespace Messages

// From src/Messaging/0x004D20E0_Messages_Post.cpp
namespace Messages
{
void Post(void *message, void *receiver);
} // namespace Messages

// FUNCTION: 0x004D20E0
void Messages::Post(void *message, void *receiver)
{
    PostedMessage m(static_cast<MessageReceiver *>(receiver), static_cast<Message *>(message));
    MessageRegistry::Get()->Post(m);
}

// From src/Messaging/0x00524BE0_Messages_FromCallbackText.cpp
namespace Messages
{
// "Receiver.Path MessageName args": the receiver the token path names and the
// message the rest of the text builds.
PostedMessage FromCallbackText(const ECBase::ECString &text);
} // namespace Messages
