#include <string.h>
namespace DirtySDK {
struct SocketAddress { unsigned short family; unsigned char portHi, portLo; unsigned address; unsigned pad8, padC; };
void SocketGetLocalAddress(SocketAddress*, int, const SocketAddress*, int);
// FUNCTION: 0x0044A080
unsigned NetConnQueryLocalAddress() {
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

