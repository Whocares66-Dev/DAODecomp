#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A8440
void DADM::StartQueuedDownloads()
{
    for (unsigned int i = 0; i < messages.size(); ++i) {
        if (!IsIdle()) return;
        if (messages[i]->state == 4)
            RequestDownloadOf(messages[i]);
    }
}
