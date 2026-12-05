// TOOLCHAIN: rtm
#include <winsock2.h>
#include <string.h>
#include "DirtySDK/NetConn.h"
#include "DirtySDK/Socket.h"

namespace DirtySDK
{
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
