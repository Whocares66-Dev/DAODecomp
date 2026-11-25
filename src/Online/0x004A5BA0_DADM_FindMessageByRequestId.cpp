#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A5BA0
DADM::MessageEntry* DADM::FindMessageByRequestId(int id)
{
    MessageEntry* result = 0;
    unsigned count = messages.size();
    for (unsigned i = 0; i < count; ++i) {
        if (messages[i]->requestId == id) {
            result = messages[i];
            break;
        }
    }
    return result;
}
