// The original translation unit of the object 0x0077C8F0..0x0077C9D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AcquireItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AcquireItemMessage::s_classInfo = {-1, 0};

unsigned int AcquireItemMessage::GetType::s_guard;

// From src/Messaging/0x0077C8F0_AcquireItemMessage_Clone.cpp
// FUNCTION: 0x0077C8F0
void *AcquireItemMessage::Clone()
{
    return new AcquireItemMessage(*this);
}

// From src/Messaging/0x0077C960_AcquireItemMessage_GetName.cpp
// FUNCTION: 0x0077C960
void *AcquireItemMessage::GetName()
{
    static ECBase::ECString s_name(L"AcquireItemMessage");
    return &s_name;
}
