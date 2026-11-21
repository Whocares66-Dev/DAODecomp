#define WINSOCK_API_LINKAGE __declspec(dllimport)
#include <winsock2.h>

class CNetLayerInternal {
public:
    int winsockStarted;
    void StartWinSock();
};

// FUNCTION: 0x00A43880
void CNetLayerInternal::StartWinSock()
{
    WSADATA wsaData;
    if (WSAStartup(2, &wsaData) == 0) {
        if ((char)wsaData.wVersion == 2 && (char)(wsaData.wVersion >> 8) == 0) {
            winsockStarted = 1;
            return;
        }
        WSACleanup();
    }
    winsockStarted = 0;
}

