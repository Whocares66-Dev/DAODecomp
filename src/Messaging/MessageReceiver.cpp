#include "../../include/Messages/MessageReceiver.h"
// The registry header uses a class for the Messages::Send declaration.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

// The posted-message removal routine is defined in 0x004D8970_FUN_004D8970.cpp.
struct Object {
    void FUN_004D8970(int value);
};

// From src/Messaging/0x004E98C0_Messages_MessageReceiver_MessageReceiver.cpp
// FUNCTION: 0x004E98C0
Messages::MessageReceiver::MessageReceiver()
{
    unk4 = true;
}

// From src/Messaging/0x004E98D0_Messages_MessageReceiver_MessageReceiver_copy.cpp
// FUNCTION: 0x004E98D0
Messages::MessageReceiver::MessageReceiver(const Messages::MessageReceiver& source)
{
}

// From src/Messaging/0x004E98E0_Messages_MessageReceiver_GetClassInfo.cpp
// FUNCTION: 0x004E98E0
Messages::ClassInfo* Messages::MessageReceiver::GetClassInfo()
{
    return &s_classInfo;
}

// From src/Messaging/0x004E98F0_Messages_MessageReceiver_MessageReceiver.cpp
// FUNCTION: 0x004E98F0
Messages::MessageReceiver::~MessageReceiver()
{
    reinterpret_cast<Object*>(MessageRegistry::Get())->FUN_004D8970(reinterpret_cast<int>(this));
}

// From src/Messaging/0x00692DF0_Messages_MessageReceiver_CallInitMessageReceiver.cpp
// FUNCTION: 0x00692DF0
int Messages::MessageReceiver::CallInitMessageReceiver()
{
    return RegisterClass();
}

