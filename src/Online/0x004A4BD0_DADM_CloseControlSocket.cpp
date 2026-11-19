#include <windows.h>

namespace std {
class wstring {
public:
    ~wstring() throw();
    int unk[5];
};
}

class DADM : public std::wstring {
public:
    void CloseControlSocket();
    int pad0[(0x1c - 0x14) / 4];
    int unk1C;
    int pad1[(0x48 - 0x20) / 4];
    SOCKET unk48;
};

// FUNCTION: 0x004A4BD0
void DADM::CloseControlSocket()
{
    if (unk1C == 4 && unk48 != 1) {
        closesocket(unk48);
    }
}
