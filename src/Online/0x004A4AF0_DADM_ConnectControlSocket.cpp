#include <windows.h>
#include <string.h>

namespace std {
class wstring {
public:
    ~wstring() throw();
    int unk[5];
};
}

class DADM : public std::wstring {
public:
    bool ConnectControlSocket();
    int pad0[(0x1c - 0x14) / 4];
    int unk1C;
    int pad1[(0x48 - 0x20) / 4];
    SOCKET unk48;
    int pad2[(0x17c - 0x4c) / 4];
    unsigned short unk17C;
};

// FUNCTION: 0x004A4AF0
bool DADM::ConnectControlSocket()
{
    if (unk1C == 4) {
        return true;
    }
    unk48 = socket(2, 1, 0);
    unsigned long ip = inet_addr("127.0.0.1");
    sockaddr sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_family = 2;
    unsigned short port = htons(unk17C);
    *(unsigned short*)sa.sa_data = port;
    *(unsigned long*)&sa.sa_data[2] = ip;
    int r = connect(unk48, &sa, 16);
    if (r != 0) {
        if (unk48 != INVALID_SOCKET) {
            closesocket(unk48);
            unk48 = INVALID_SOCKET;
        }
        return false;
    }
    u_long mode = 1;
    int r2 = ioctlsocket(unk48, 0x8004667E, &mode);
    bool ok = r2 == 0;
    return ok;
}
