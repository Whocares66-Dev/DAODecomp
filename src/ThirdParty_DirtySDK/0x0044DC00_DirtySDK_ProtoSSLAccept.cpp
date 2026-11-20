#include <string.h>
namespace DirtySDK {
struct ProtoSSLRef { void* socket; char pad[0x108]; char address[16]; int state; };
void* SocketAccept(void*, void*, int*);
void SocketClose(void*);
void* ProtoSSLCreate();
// FUNCTION: 0x0044DC00
ProtoSSLRef* ProtoSSLAccept(ProtoSSLRef* listener, int secure, void* address, int* length) {
    if (secure) return 0;
    void* socket = SocketAccept(listener->socket, address, length);
    if (!socket) return 0;
    ProtoSSLRef* result = (ProtoSSLRef*)ProtoSSLCreate();
    if (!result) { SocketClose(socket); return 0; }
    result->socket = socket;
    memcpy(result->address, address, *length);
    result->state = 0x1f;
    return result;
}
}
