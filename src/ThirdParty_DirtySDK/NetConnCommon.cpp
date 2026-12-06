// TOOLCHAIN: rtm
#include "DirtySDK/NetConn.h"
#include "DirtySDK/Net.h"

namespace DirtySDK
{
struct NetConnIdleHook
{
    NetConnIdleCallback proc;
    void *ref;
};

NetConnIdleHook g_netConnIdleHooks[32] = {0};
} // namespace DirtySDK

unsigned char g_netConnMacAddr[16] = {0};

namespace DirtySDK
{
unsigned g_netConnStatusFlags = 0;

unsigned char g_netConnStateByte = 0;
} // namespace DirtySDK

char g_netConnVersionStr[14] = {0};

namespace DirtySDK
{
static const char s_netConnHexDigits[16] = {'0', '1', '2', '3', '4', '5', '6', '7',
                                            '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};

// FUNCTION: 0x00447F60
char *NetConnGetMacAddressString()
{
    if (!g_netConnVersionStr[0] && NetConnStatus('macx', 0, g_netConnMacAddr, 16) > 0)
    {
        g_netConnVersionStr[0] = '$';
        for (int i = 0; i < 6; ++i)
        {
            g_netConnVersionStr[2 * i + 1] = s_netConnHexDigits[g_netConnMacAddr[i] >> 4];
            g_netConnVersionStr[2 * i + 2] = s_netConnHexDigits[g_netConnMacAddr[i] & 15];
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
} // namespace DirtySDK
