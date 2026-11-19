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
    bool SendToControlSocket(void* data, unsigned int length);
    int pad0[(0x1c - 0x14) / 4];
    int unk1C;
    int pad1[(0x48 - 0x20) / 4];
    SOCKET unk48;
};

// FUNCTION: 0x004A4CD0
bool DADM::SendToControlSocket(void* data, unsigned int length)
{
    bool result = false;
    if (unk1C == 4 && unk48 != INVALID_SOCKET) {
        int n = send(unk48, (const char*)data, (int)length, 0);
        if (n != -1) {
            result = true;
        }
    }
    return result;
}
