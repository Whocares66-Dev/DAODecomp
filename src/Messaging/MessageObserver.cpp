#include "../../include/Messages/MessageObserver.h"

extern unsigned int DAT_00C1D1B4;

namespace Messages {
void Send(void* a, void* b);
}

__forceinline Messages::Observer::Observer(const Observer& source)
    : observed(source.observed)
{
}

// From src/Messaging/0x00402A90_Messages_MessageObserver_RegisterClass.cpp
// FUNCTION: 0x00402A90
int Messages::MessageObserver::RegisterClass()
{
    unsigned int flag = 1;
    if ((DAT_00C1D1B4 & flag) == 0) {
        DAT_00C1D1B4 = DAT_00C1D1B4 | flag;
        s_classInfo.parent = &MessageReceiver::s_classInfo;
    }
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
void Messages::MessageObserver::OnNotify(void* message)
{
    Send(message, this);
}

// From src/Messaging/0x004C5170_Messages_MessageObserver_GetClassInfo.cpp
// FUNCTION: 0x004C5170
Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    unsigned int flag = 1;
    if ((DAT_00C1D1B4 & flag) == 0) {
        DAT_00C1D1B4 = DAT_00C1D1B4 | flag;
        s_classInfo.parent = &MessageReceiver::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004C51F0_Messages_MessageObserver_MessageObserver_constMessages_MessageObserver.cpp
// FUNCTION: 0x004C51F0
Messages::MessageObserver::MessageObserver(const MessageObserver& source)
    : MessageReceiver(source), Observer(source)
{
}

// From src/Messaging/0x004C5270_Messages_MessageObserver_Clone.cpp
// FUNCTION: 0x004C5270
Messages::MessageObserver* Messages::MessageObserver::Clone()
{
    return new Messages::MessageObserver(*this);
}

