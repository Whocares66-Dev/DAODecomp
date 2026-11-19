#include <winsock2.h>

void __cdecl operator_delete(void* p);

struct NetString {
    union {
        char buf[16];
        char* ptr;
    };
    unsigned int size;
    unsigned int cap;
};

struct NetStrHolder {
    int unk0;
    NetString str;
};

struct NetHostName {
    NetStrHolder* FUN_004C3AE0(NetStrHolder* out);
};

class CNetLayerInternal {
public:
    char pad0[0xcd0];
    unsigned int tcpSockets[8];
    int tcpStates[8];
    int ConnectTcpSocket(unsigned int index, void* host, int port);
};

// FUNCTION: 0x00A45320
int CNetLayerInternal::ConnectTcpSocket(unsigned int index, void* host, int port)
{
    if (tcpStates[index] == 1 || index > 8) {
        return 0;
    }
    NetStrHolder tmp;
    NetStrHolder* r = ((NetHostName*)host)->FUN_004C3AE0(&tmp);
    const char* name;
    if (r->str.cap >= 16) {
        name = r->str.ptr;
    } else {
        name = (const char*)&r->str.buf;
    }
    hostent* he = gethostbyname(name);
    if (tmp.str.cap >= 16) {
        operator_delete(tmp.str.ptr);
    }
    tmp.str.cap = 15;
    tmp.str.size = 0;
    tmp.str.buf[0] = 0;
    if (he == 0) {
        return 0;
    }
    SOCKET s = socket(2, 1, 6);
    if (s == (SOCKET)-1) {
        return 0;
    }
    sockaddr sa;
    sa.sa_family = 2;
    *(unsigned int*)&sa.sa_data[2] = *(unsigned int*)*he->h_addr_list;
    *(unsigned short*)&sa.sa_data[0] = htons((u_short)port);
    int c = connect(s, &sa, 16);
    if (c == -1) {
        return 0;
    }
    tcpSockets[index] = s;
    tcpStates[index] = 1;
    return 1;
}
