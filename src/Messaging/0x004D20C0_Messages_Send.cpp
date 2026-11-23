#include "MessageRegistry.h"

// FUNCTION: 0x004D20C0
bool Messages::Send(Message* message, MessageReceiver* receiver)
{
    if (receiver != 0)
        return MessageRegistry::Get()->Dispatch(receiver, message);
    return false;
}
