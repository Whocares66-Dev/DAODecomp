#include "ECBase/ECString.h"
#include "MessageRegistry.h"
#include <istream>
#include <hash_map>

// From src/Messaging/0x004D1FC0_Messages_EnsureMessageSuffix.cpp
namespace Messages
{
// FUNCTION: 0x004D1FC0
ECBase::ECString EnsureMessageSuffix(const ECBase::ECString& name)
{
    ECBase::ECString result(name);
    if (result.Right(7) != L"Message") {
        result.append(L"Message");
    }
    return result;
}
}

// From src/Messaging/0x004D20C0_Messages_Send.cpp
// FUNCTION: 0x004D20C0
bool Messages::Send(Message* message, MessageReceiver* receiver)
{
    if (receiver != 0)
        return MessageRegistry::Get()->Dispatch(receiver, message);
    return false;
}

// From src/Messaging/0x004EDC90_Messages_StreamReadInt2.cpp
namespace Messages
{
// FUNCTION: 0x004EDC90
void* StreamReadInt2(std::wistream* stream, int* value)
{
    *stream >> *value;
    *stream >> value[1];
    return stream;
}
}

// From src/Messaging/0x004EDCC0_Messages_StreamReadInt4.cpp
namespace Messages
{
// FUNCTION: 0x004EDCC0
void* StreamReadInt4(std::wistream* stream, int* values)
{
    *stream >> values[0];
    *stream >> values[1];
    *stream >> values[2];
    *stream >> values[3];
    return stream;
}
}

// From src/Messaging/0x004EDD30_Messages_StreamReadFloat4.cpp
namespace Messages
{
// FUNCTION: 0x004EDD30
void* StreamReadFloat4(std::wistream* stream, float* value)
{
    *stream >> value[0];
    *stream >> value[1];
    *stream >> value[2];
    *stream >> value[3];
    return stream;
}
}

// From src/Messaging/0x00613A30_Messages_GetBindingTextRegistry.cpp
namespace GUI
{
struct SharedMapEntry {
    int a;
    int b;
    int c;
};
}

class MessageFactoryRegistry
{
public:
    static void* GetBindingTextRegistry();
};

// FUNCTION: 0x00613A30
void* MessageFactoryRegistry::GetBindingTextRegistry()
{
    static stdext::hash_map<unsigned int, GUI::SharedMapEntry> s_registry;
    return &s_registry;
}
