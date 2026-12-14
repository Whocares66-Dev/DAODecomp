#include "Messages/MessageReceiver.h"
#include "Messages/ClassInfo.h"
#include "MessageRegistry.h"

// FUNCTION: 0x004E98C0
Messages::MessageReceiver::MessageReceiver()
{
    enabled = true;
}

// From
// src/Messaging/0x004E98D0_Messages_MessageReceiver_MessageReceiver_copy.cpp
// FUNCTION: 0x004E98D0
Messages::MessageReceiver::MessageReceiver(const Messages::MessageReceiver &source)
{
}

// FUNCTION: 0x004E98E0
Messages::ClassInfo *Messages::MessageReceiver::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x004E98F0
Messages::MessageReceiver::~MessageReceiver()
{
    MessageRegistry::Get()->RemovePostedForReceiver(this);
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Messages::MessageReceiver::RegisterClass()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Messages::MessageReceiver::RegisterMessageHandlers()
{
}
