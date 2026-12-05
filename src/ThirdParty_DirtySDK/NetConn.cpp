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

NetConnRef *g_netConn;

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
} // namespace DirtySDK
