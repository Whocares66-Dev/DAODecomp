#include "../../include/Messages/MessageReceiver.h"

class MessageRegistry {
public:
    static MessageRegistry* Get();
    void FUN_004D8970(Messages::MessageReceiver* p);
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
int* Messages::MessageReceiver::GetClassInfo()
{
    return &s_classInfo;
}

// From src/Messaging/0x004E98F0_Messages_MessageReceiver_MessageReceiver.cpp
// FUNCTION: 0x004E98F0
Messages::MessageReceiver::~MessageReceiver()
{
    MessageRegistry::Get()->FUN_004D8970(this);
}

// From src/Messaging/0x00692DF0_Messages_MessageReceiver_CallInitMessageReceiver.cpp
// FUNCTION: 0x00692DF0
int Messages::MessageReceiver::CallInitMessageReceiver()
{
    return RegisterClass();
}

