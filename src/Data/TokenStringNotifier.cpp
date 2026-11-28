#include "SmartData/TokenStringNotifier.h"
#include "Messages/Message.h"

namespace Messages
{
bool Send(const Message &message, MessageReceiver *receiver);
}

// From src/Data/0x005C75A0_SmartData_TokenStringNotifier_Notify.cpp
// FUNCTION: 0x005C75A0
void SmartData::TokenStringNotifier::UpdateValue()
{
    Messages::Send(*notificationMessage, notificationReceiver);
}

// From
// src/Data/0x005C76E0_SmartData_TokenStringNotifier_TokenStringNotifier.cpp
// FUNCTION: 0x005C76E0
SmartData::TokenStringNotifier::~TokenStringNotifier()
{
    delete notificationMessage;
}

// From
// src/Data/0x005C7CB0_SmartData_TokenStringNotifier_TokenStringNotifier.cpp
// FUNCTION: 0x005C7CB0
SmartData::TokenStringNotifier::TokenStringNotifier(void *path, void *message, void *receiver)
    : TokenStringObserver(path, 0.0f)
{
    notificationMessage = static_cast<Messages::Message *>(message);
    notificationReceiver = static_cast<Messages::MessageReceiver *>(receiver);
}
