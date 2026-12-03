#include "Messages/MessageReceiver.h"
#include "Messages/ClassInfo.h"
#include "MessageRegistry.h"

Messages::ClassInfo Messages::MessageReceiver::s_classInfo = {-1, 0};

// From src/Messaging/0x004E98C0_Messages_MessageReceiver_MessageReceiver.cpp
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

// From src/Messaging/0x004E98E0_Messages_MessageReceiver_GetClassInfo.cpp
// FUNCTION: 0x004E98E0
Messages::ClassInfo *Messages::MessageReceiver::GetClassInfo()
{
    return &s_classInfo;
}

// From src/Messaging/0x004E98F0_Messages_MessageReceiver_MessageReceiver.cpp
// FUNCTION: 0x004E98F0
Messages::MessageReceiver::~MessageReceiver()
{
    MessageRegistry::Get()->RemovePostedForReceiver(reinterpret_cast<int>(this));
}

// From
// src/Messaging/0x00692DF0_Messages_MessageReceiver_CallInitMessageReceiver.cpp
// FUNCTION: 0x00692DF0
int Messages::MessageReceiver::CallInitMessageReceiver()
{
    return (int)RegisterClass();
}

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x005BDCF0): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
int Messages::MessageReceiver::RegisterClass()
{
}
#pragma warning(pop)

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Messages::MessageReceiver::RegisterMessageHandlers()
{
}
