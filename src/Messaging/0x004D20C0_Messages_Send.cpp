#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
// FUNCTION: 0x004D20C0
bool Messages::Send(void* param_1, void* param_2)
{
    if (param_2 != 0) {
        return MessageRegistry::Get()->Dispatch(static_cast<Message*>(param_2), static_cast<Message*>(param_1));
    }
    return false;
}
