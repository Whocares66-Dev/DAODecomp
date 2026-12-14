#include "PCH/GUIPCH.h"
#include "Messages/MessageObserver.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"

// FUNCTION: 0x004C5080
Messages::MessageObserver::MessageObserver()
{
}

// FUNCTION: 0x004C50E0
Messages::MessageObserver::~MessageObserver()
{
}

// FUNCTION: 0x004C5150
void Messages::MessageObserver::OnNotify(void *message)
{
    Send(static_cast<Message *>(message), static_cast<MessageReceiver *>(this));
}

// FUNCTION: 0x004C5170
Messages::ClassInfo *Messages::MessageObserver::GetClassInfo()
{
    return StaticClassInfo();
}

// From
// src/Messaging/0x004C51F0_Messages_MessageObserver_MessageObserver_constMessages_MessageObserver.cpp
// FUNCTION: 0x004C51F0
Messages::MessageObserver::MessageObserver(const MessageObserver &source) : MessageReceiver(source), Observer(source)
{
}

// FUNCTION: 0x004C5270
Messages::MessageObserver *Messages::MessageObserver::Clone()
{
    return new Messages::MessageObserver(*this);
}
