#include "../../include/MessageRegistry.h"

extern MessageRegistry* g_messageRegistry;

// From src/Messaging/0x004740B0_MessageRegistry_Get.cpp
// FUNCTION: 0x004740B0
MessageRegistry* MessageRegistry::Get()
{
    if (g_messageRegistry == 0) {
        g_messageRegistry = new MessageRegistry();
    }
    return g_messageRegistry;
}
