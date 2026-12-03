#include "Messages/MessageObserver.h"
#include "SmartData/SmartObject.h"

Messages::ClassInfo Messages::MessageObserver::s_classInfo = {-1, 0};

namespace Messages
{
class Message;
class MessageReceiver;
bool Send(Message *message, MessageReceiver *receiver);
} // namespace Messages

// From src/Messaging/0x00402A90_Messages_MessageObserver_RegisterClass.cpp
// FUNCTION: 0x00402A90
int Messages::MessageObserver::RegisterClass()
{
    SmartData::MessageObserverClassInfo();
    return 1;
}

// From src/Messaging/0x004C5080_Messages_MessageObserver_MessageObserver.cpp
// FUNCTION: 0x004C5080
Messages::MessageObserver::MessageObserver()
{
}

// From src/Messaging/0x004C50E0_Messages_MessageObserver_MessageObserver.cpp
// FUNCTION: 0x004C50E0
Messages::MessageObserver::~MessageObserver()
{
}

// From src/Messaging/0x004C5150_Messages_MessageObserver_OnNotify.cpp
// FUNCTION: 0x004C5150
void Messages::MessageObserver::OnNotify(void *message)
{
    Send(reinterpret_cast<Message *>(message), reinterpret_cast<MessageReceiver *>(this));
}

// From src/Messaging/0x004C5170_Messages_MessageObserver_GetClassInfo.cpp
// FUNCTION: 0x004C5170
Messages::ClassInfo *Messages::MessageObserver::GetClassInfo()
{
    return SmartData::MessageObserverClassInfo();
}

// From
// src/Messaging/0x004C51F0_Messages_MessageObserver_MessageObserver_constMessages_MessageObserver.cpp
// FUNCTION: 0x004C51F0
Messages::MessageObserver::MessageObserver(const MessageObserver &source) : MessageReceiver(source), Observer(source)
{
}

// From src/Messaging/0x004C5270_Messages_MessageObserver_Clone.cpp
// FUNCTION: 0x004C5270
Messages::MessageObserver *Messages::MessageObserver::Clone()
{
    return new Messages::MessageObserver(*this);
}
