#include "LoadGameMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo LoadGameMessage::s_classInfo = {-1, 0};
unsigned int LoadGameMessage::GetType::s_guard;

// From src/Messaging/0x00777BD0_LoadGameMessage_Create.cpp
// FUNCTION: 0x00777BD0
void *LoadGameMessage::Create()
{
    return new LoadGameMessage();
}
