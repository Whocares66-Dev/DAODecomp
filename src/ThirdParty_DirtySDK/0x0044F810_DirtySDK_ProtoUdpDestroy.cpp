#include <string.h>
#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace FESL { void Free(void* ptr, unsigned int tag, int group); }
namespace DirtySDK {
struct NetCrit { int unk0; int unk4; int unk8; CRITICAL_SECTION crit; };
void SocketClose(int socket);
void NetCritKill(NetCrit* crit);

// FUNCTION: 0x0044F810
void ProtoUdpDestroy(int* udp) {
    int socket = udp[0];
    if (socket != 0) {
        SocketClose(socket);
        udp[0] = 0;
    }
    _ReadWriteBarrier();
    memset(udp + 16, 0, 16);
    _ReadWriteBarrier();
    NetCritKill((NetCrit*)(udp + 1));
    FESL::Free(udp, 0x70756470, udp[10]);
}
}
