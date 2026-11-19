#include <windows.h>

class DADM {
public:
    void CloseHeartBeatSocket();
    int pad0[0x1c / 4];
    int heartBeatState;     // +0x1C
    int pad1[1];
    SOCKET heartBeatSocket; // +0x24
};

// FUNCTION: 0x004A4AD0
void DADM::CloseHeartBeatSocket()
{
    if (heartBeatState == 2 && heartBeatSocket != INVALID_SOCKET) {
        closesocket(heartBeatSocket);
    }
}
