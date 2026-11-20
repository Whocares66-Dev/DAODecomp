#include <string.h>
namespace DirtySDK {
struct NetCrit { int pad[10]; };
struct ProtoUdp { int active; NetCrit crit; char *buffer; unsigned size; unsigned capacity; unsigned read; unsigned write; };
struct Sender { int a,b,c,d; };
void NetCritEnter(NetCrit*);
void NetCritLeave(NetCrit*);
// FUNCTION: 0x0044F5C0
int ProtoUdpRecv(ProtoUdp* udp, void* dest, unsigned length, Sender* sender) {
    unsigned count = 0;
    if (!udp->active) return -1;
    NetCritEnter(&udp->crit);
    unsigned pos = (udp->size + udp->read + 20) % udp->capacity;
    if (pos != udp->write) {
        char* entry = udp->buffer + pos;
        count = *(unsigned*)entry;
        if (length < count) {
            count = -1; goto done;
        }
        if (sender) *sender = *(Sender*)(entry + 4);
        memcpy(dest, entry + 20, count);
        udp->read = pos;
    }
done: NetCritLeave(&udp->crit);
    return count;
}
}


