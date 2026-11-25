#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A4AF0
bool DADM::ConnectControlSocket()
{
    if (state == 4) {
        return true;
    }
    controlSocket = socket(2, 1, 0);
    unsigned long ip = inet_addr("127.0.0.1");
    sockaddr sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_family = 2;
    unsigned short port = htons((unsigned short)tcpPort);
    *(unsigned short*)sa.sa_data = port;
    *(unsigned long*)&sa.sa_data[2] = ip;
    int r = connect(controlSocket, &sa, 16);
    if (r != 0) {
        if (controlSocket != INVALID_SOCKET) {
            closesocket(controlSocket);
            controlSocket = INVALID_SOCKET;
        }
        return false;
    }
    u_long mode = 1;
    int r2 = ioctlsocket(controlSocket, 0x8004667E, &mode);
    bool ok = r2 == 0;
    return ok;
}
