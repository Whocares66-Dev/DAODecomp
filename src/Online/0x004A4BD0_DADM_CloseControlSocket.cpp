#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A4BD0
void DADM::CloseControlSocket()
{
    if (state == 4 && controlSocket != 1) {
        closesocket(controlSocket);
    }
}
