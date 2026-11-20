#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace DirtySDK {
struct NetCritT { char data[0x28]; };
struct SockAddr { unsigned short family, port; unsigned int addr, zero[2]; };
struct ProtoUdp { void* socket; NetCritT crit; char* buffer; unsigned int size, capacity, read, write; unsigned short unk40, port; unsigned int addr; };
int NetCritTry(NetCritT*);
void NetCritLeave(NetCritT*);
int SocketRecvfrom(void*, void*, int, int, SockAddr*, int*);
// FUNCTION: 0x0044F690
void ProtoUdpUpdate(ProtoUdp* udp) {
 if (udp->socket && NetCritTry(&udp->crit)) {
  while (udp->read != udp->write) {
    int* entry = (int*)(udp->write + udp->buffer);
    SockAddr from;
    int len = 16;
    int result = SocketRecvfrom(udp->socket, entry + 5, udp->size, 0, &from, &len);
    if (result <= 0) break;
    if (!((from.addr != udp->addr) & (udp->addr != 0)) && !((from.port != udp->port) & (udp->port != 0))) {
     entry[0] = result;
     *(SockAddr*)(entry + 1) = from;
     udp->write = (udp->write + udp->size + 20) % udp->capacity;
    }
  }
  NetCritLeave(&udp->crit);
  _ReadWriteBarrier();
 }
}
}


