#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A4CD0
bool DADM::SendToControlSocket(void* data, unsigned int length)
{
    bool result = false;
    if (state == 4 && controlSocket != INVALID_SOCKET) {
        int n = send(controlSocket, (const char*)data, (int)length, 0);
        if (n != -1) {
            result = true;
        }
    }
    return result;
}
