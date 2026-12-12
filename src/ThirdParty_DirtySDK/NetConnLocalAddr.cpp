// TOOLCHAIN: rtm
// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT
#include <winsock2.h>
#include <string.h>
#include "DirtySDK/NetConn.h"
#include "DirtySDK/Socket.h"

namespace DirtySDK
{
// FUNCTION: 0x0044A080
unsigned NetConnQueryLocalAddress()
{
    sockaddr_in probe;
    sockaddr_in local;
    memset(&probe, 0, sizeof(probe));
    probe.sin_family = AF_INET;
    unsigned char *port = (unsigned char *)&probe.sin_port;
    port[0] = 0;
    port[1] = 79;
    probe.sin_addr.s_impno = 1;
    probe.sin_addr.s_lh = 1;
    probe.sin_addr.s_host = 168;
    probe.sin_addr.s_net = 192;
    memset(&local, 0, sizeof(local));
    SocketGetLocalAddress((sockaddr *)&local, sizeof(local), (sockaddr *)&probe, sizeof(probe));
    const in_addr &ip = local.sin_addr;
    return (static_cast<unsigned>(ip.s_net) << 24) | (ip.s_host << 16) | (ip.s_lh << 8) | ip.s_impno;
}
} // namespace DirtySDK
