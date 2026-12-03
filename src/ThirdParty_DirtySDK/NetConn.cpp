// TOOLCHAIN: rtm
#include <winsock2.h>
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/NetConn.h"
#include "DirtySDK/Socket.h"
#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/Net.h"
#include <windows.h>
#include <nb30.h>
#include <string.h>
#include "DirtySDK/Crypt.h"

namespace DirtySDK
{
struct NetConnRef
{
    unsigned group;
    int state;
    ProtoUpnpRef *upnp;
};

struct NetConnIdleHook
{
    NetConnIdleCallback proc;
    void *ref;
};

NetConnRef *g_netConn;
NetConnIdleHook g_netConnIdleHooks[32];

} // namespace DirtySDK

unsigned char g_netConnMacAddr[16];

char g_netConnVersionStr[14];

namespace DirtySDK
{
unsigned g_netConnStatusFlags;

unsigned char g_netConnStateByte;

// FUNCTION: 0x00444CC0
int NetConnGetMacAddressNetbios(unsigned char *buffer)
{
    int controlBlock[sizeof(NCB) / sizeof(int)];
    NCB &ncb = *(NCB *)controlBlock;
    memset(&ncb, 0, sizeof(ncb));
    ncb.ncb_command = 0x32;
    ncb.ncb_lana_num = 0;
    while (Netbios(&ncb) != 0 && ++ncb.ncb_lana_num < 10)
    {
    }
    if (ncb.ncb_lana_num < 10)
    {
        int lana = ncb.ncb_lana_num;
        memset(&ncb, 0, sizeof(ncb));
        ncb.ncb_command = 0x33;
        ncb.ncb_lana_num = (unsigned char)lana;
        strcpy((char *)ncb.ncb_callname, "*               ");
        ncb.ncb_buffer = buffer;
        ncb.ncb_length = 0xf0;
        if (Netbios(&ncb) == 0)
            return 0;
    }
    return -1;
}

// FUNCTION: 0x00444D80
unsigned int NetConnStartup(const char *params)
{
    NetConnRef *conn = g_netConn;
    int memGroup = DirtyMemGroupQuery();
    if (conn != 0)
        return 0xffffffffu;
    conn = (NetConnRef *)FESL::Alloc(0xc, 0x6e636f6e, memGroup);
    if (conn == 0)
        return 0xfffffffeu;
    memset(&conn->state, 0, 8);
    int zero = 0;

    conn->group = memGroup;
    conn->state = zero;
    SocketCreate(2);
    conn->upnp = ProtoUpnpCreate();
    g_netConn = (NetConnRef *)conn;
    return 0;
}

// FUNCTION: 0x00444DE0
int NetConnConnect(const void *config, const char *options, int flags)
{
    NetConnRef *conn = g_netConn;
    if (conn->state == 0)
    {
        conn->state = 1;
        if (conn->upnp != 0)
            ProtoUpnpControl(conn->upnp, 0x6d616372, 0x64736367, 0, 0);
    }
    return 0;
}

// FUNCTION: 0x00444E20
int NetConnDisconnect()
{
    if (g_netConn->state == 1)
        g_netConn->state = 0;
    return 0;
}

// FUNCTION: 0x00444E40
int NetConnStatus(int selector, int value, void *buffer, int length)
{

    if (selector == 'open')
        return g_netConn != 0;
    if (!g_netConn)
        return -1;
    if (selector == 'addr')
        return NetConnQueryLocalAddress();
    if (selector == 'bbnd')
        return 1;
    if (selector == 'conn')
        return g_netConn->state == 1 ? '+onl' : '-dsc';
    if (selector == 'macx')
    {
        int adapterStorage[0xf0 / sizeof(int)];
        ADAPTER_STATUS &adapter = *(ADAPTER_STATUS *)adapterStorage;
        NetConnGetMacAddressNetbios((unsigned char *)&adapter);
        memcpy(buffer, adapter.adapter_address, sizeof(adapter.adapter_address));

        return 1;
    }
    if (selector == 'onln')
        return g_netConn->state == 1;
    return selector == 'type' ? 4 : -1;
}

// FUNCTION: 0x00444F20
int NetConnShutdown(unsigned int shutdownFlags)
{
    if (!g_netConn)
        return -1;
    ProtoUpnpRef *upnp = g_netConn->upnp;
    if (upnp)
    {
        ProtoUpnpDestroy(upnp);
        g_netConn->upnp = 0;
    }
    NetConnIdleReset();
    if (g_netConn->state == 1)
        g_netConn->state = 0;
    SocketDestroy(0);
    FESL::Free(g_netConn, 0x6e636f6e, g_netConn->group);
    g_netConn = 0;
    return 0;
}

// FUNCTION: 0x00447F60
char *NetConnGetMacAddressString()
{
    if (!g_netConnVersionStr[0] && NetConnStatus('macx', 0, g_netConnMacAddr, 16) > 0)
    {
        g_netConnVersionStr[0] = '$';
        for (int i = 0; i < 6; ++i)
        {
            g_netConnVersionStr[2 * i + 1] = "0123456789abcdefrecvthread"[g_netConnMacAddr[i] >> 4];
            g_netConnVersionStr[2 * i + 2] = "0123456789abcdefrecvthread"[g_netConnMacAddr[i] & 15];
        }

        g_netConnVersionStr[13] = 0;
    }
    return g_netConnVersionStr;
}

// FUNCTION: 0x00448090
int NetConnIdleAdd(NetConnIdleCallback proc, void *ref)
{
    int i = 0;
    do
    {
        if (g_netConnIdleHooks[i].proc == proc && g_netConnIdleHooks[i].ref == ref)
            return -1;
        if (!g_netConnIdleHooks[i].proc)
        {
            g_netConnIdleHooks[i].ref = ref;
            g_netConnIdleHooks[i].proc = proc;
            return 0;
        }
        ++i;
    } while (i < 32);
    return -2;
}

// FUNCTION: 0x004480E0
int NetConnIdleDel(NetConnIdleCallback proc, void *ref)
{
    int i = 0;
    while (g_netConnIdleHooks[i].proc != proc || g_netConnIdleHooks[i].ref != ref)
    {
        ++i;
        if (i >= 32)
            return -1;
    }
    g_netConnIdleHooks[i].proc = 0;
    g_netConnIdleHooks[i].ref = 0;
    return 0;
}

// FUNCTION: 0x00448130
void NetConnIdle()
{
    if (NetConnStatus('open', 0, 0, 0))
    {
        unsigned tick = NetTick();
        if (!g_netConnStateByte)
        {
            g_netConnStatusFlags = NetTick() - 5;
            g_netConnStateByte = 1;
        }
        if ((int)(NetTick() - g_netConnStatusFlags) >= 5)
        {
            g_netConnStatusFlags = tick;
            for (NetConnIdleHook *hook = g_netConnIdleHooks; (int)hook < (int)(g_netConnIdleHooks + 32); ++hook)
            {
                if (hook->proc)
                    hook->proc(hook->ref, tick);
            }
        }
    }
}

// FUNCTION: 0x004481B0
void NetConnIdleReset()
{
    NetConnIdleHook *p = g_netConnIdleHooks;
    do
    {
        if (p->proc != 0)
        {
            p->proc = 0;
            p->ref = 0;
        }
        ++p;
    } while ((int)p < (int)(g_netConnIdleHooks + 32));
}

// FUNCTION: 0x0044A080
unsigned NetConnQueryLocalAddress()
{
    int probeStorage[4], localStorage[4];
    sockaddr_in &probe = *(sockaddr_in *)probeStorage;
    sockaddr_in &local = *(sockaddr_in *)localStorage;
    memset(&probe, 0, sizeof(probe));
    probe.sin_family = 2;
    ((unsigned char *)&probe)[2] = 0;
    ((unsigned char *)&probe)[3] = 79;
    ((unsigned char *)&probe)[7] = 1;
    ((unsigned char *)&probe)[6] = 1;
    ((unsigned char *)&probe)[5] = 168;
    ((unsigned char *)&probe)[4] = 192;
    memset(&local, 0, sizeof(local));
    SocketGetLocalAddress((sockaddr *)&local, 16, (sockaddr *)&probe, 16);
    const unsigned char *v = (const unsigned char *)&local.sin_addr;
    return (((unsigned(v[0]) << 8) | v[1]) << 8 | v[2]) << 8 | v[3];
}
} // namespace DirtySDK
