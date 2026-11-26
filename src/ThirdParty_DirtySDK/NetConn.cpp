#include <windows.h>
#include <nb30.h>
#include <string.h>

// From src/ThirdParty_DirtySDK/0x00444CC0_DirtySDK_NetConnGetMacAddressNetbios.cpp
#pragma pack(push, 1)
struct NetbiosBlock {
    unsigned char command, retcode, lsn, num;
    unsigned char* buffer;
    unsigned short length;

    int callname[4];
    int name[4];
    unsigned char rto, sto;

    void* post;
    unsigned char lana, cmd_cplt;

    int reserved[2];
    unsigned short reservedTail;
    void* event;
};
#pragma pack(pop)
namespace DirtySDK
{
// FUNCTION: 0x00444CC0
int NetConnGetMacAddressNetbios(unsigned char* buffer)
{
    NetbiosBlock ncb;
    memset(&ncb, 0, 0x40);
    ncb.command = 0x32;
    ncb.lana = 0;
    while (Netbios((NCB*)&ncb) != 0 && ++ncb.lana < 10) { }
    if (ncb.lana < 10) {
        int lana = ncb.lana;
        memset(&ncb, 0, 0x40);
        ncb.command = 0x33;
        ncb.lana = (unsigned char)lana;
        strcpy((char*)ncb.callname, "*               ");
        ncb.buffer = buffer;
        ncb.length = 0xf0;
        if (Netbios((NCB*)&ncb) == 0)
            return 0;
    }
    return -1;
}
}

// From src/ThirdParty_DirtySDK/0x00444D80_DirtySDK_NetConnStartup.cpp
namespace FESL
{
void* __cdecl Alloc(unsigned int size, unsigned int tag, int group);
}
namespace DirtySDK
{
struct NetConn {
    int unk0;
    int state;
    void* upnp;
};
extern NetConn* g_netConn;
int DirtyMemGroupQuery();
int __cdecl SocketCreate(int family);
int __cdecl ProtoUpnpCreate();
// FUNCTION: 0x00444D80
unsigned int NetConnStartup()
{
    NetConn* conn = g_netConn;
    int memGroup = DirtyMemGroupQuery();
    if (conn != 0)
        return 0xffffffffu;
    conn = (NetConn*)FESL::Alloc(0xc, 0x6e636f6e, memGroup);
    if (conn == 0)
        return 0xfffffffeu;
    memset(&conn->state, 0, 8);
    int zero = 0;

    conn->unk0 = memGroup;
    conn->state = zero;
    SocketCreate(2);
    conn->upnp = (void*)ProtoUpnpCreate();
    g_netConn = (NetConn*)conn;
    return 0;
}
}

// From src/ThirdParty_DirtySDK/0x00447F60_DirtySDK_NetConnGetMacAddressString.cpp
namespace DirtySDK
{
int __cdecl NetConnStatus(int, int, void*, int);
}
extern unsigned char DAT_00c1dbb8[16];
extern char DAT_00c1dbd0[14];
namespace DirtySDK
{
// FUNCTION: 0x00447F60
char* NetConnGetMacAddressString()
{
    if (!DAT_00c1dbd0[0] && NetConnStatus('macx', 0, DAT_00c1dbb8, 16) > 0) {
        DAT_00c1dbd0[0] = '$';
        for (int i = 0; i < 6; ++i) {
            DAT_00c1dbd0[2 * i + 1] = "0123456789abcdefrecvthread"[DAT_00c1dbb8[i] >> 4];
            DAT_00c1dbd0[2 * i + 2] = "0123456789abcdefrecvthread"[DAT_00c1dbb8[i] & 15];
        }

        DAT_00c1dbd0[13] = 0;
    }
    return DAT_00c1dbd0;
}
}

// From src/ThirdParty_DirtySDK/0x00448090_DirtySDK_NetConnIdleAdd.cpp
namespace DirtySDK
{
struct IdleHook {
    int proc;
    int ref;
};
extern IdleHook g_netConnIdleHooks[32];
// FUNCTION: 0x00448090
int NetConnIdleAdd(int proc, int ref)
{
    int i = 0;
    do {
        if (g_netConnIdleHooks[i].proc == proc && g_netConnIdleHooks[i].ref == ref)
            return -1;
        if (!g_netConnIdleHooks[i].proc) {
            g_netConnIdleHooks[i].ref = ref;
            g_netConnIdleHooks[i].proc = proc;
            return 0;
        }
        ++i;
    } while (i < 32);
    return -2;
}
}

// From src/ThirdParty_DirtySDK/0x0044A080_DirtySDK_NetConnQueryLocalAddress.cpp
namespace DirtySDK
{
struct SocketAddress {
    unsigned short family;
    unsigned char portHi, portLo;
    unsigned address;
    unsigned pad8, padC;
};
void SocketGetLocalAddress(SocketAddress*, int, const SocketAddress*, int);
// FUNCTION: 0x0044A080
unsigned NetConnQueryLocalAddress()
{
    SocketAddress probe, local;
    memset(&probe, 0, sizeof(probe));
    probe.family = 2;
    ((unsigned char*)&probe)[2] = 0;
    ((unsigned char*)&probe)[3] = 79;
    ((unsigned char*)&probe)[7] = 1;
    ((unsigned char*)&probe)[6] = 1;
    ((unsigned char*)&probe)[5] = 168;
    ((unsigned char*)&probe)[4] = 192;
    memset(&local, 0, sizeof(local));
    SocketGetLocalAddress(&local, 16, &probe, 16);
    const unsigned char* v = (const unsigned char*)&local.address;
    return (((unsigned(v[0]) << 8) | v[1]) << 8 | v[2]) << 8 | v[3];
}
}
