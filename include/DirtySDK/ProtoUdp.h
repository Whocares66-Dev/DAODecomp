#pragma once
// DirtySDK ProtoUdp: a datagram socket wrapper. All __cdecl.
// Read from the exe; the signatures were read from the instructions and the
// call sites (parameter names are descriptive). Functions that take values in
// registers (custom register conventions) cannot be declared in C++; they are
// listed at the end.

struct sockaddr;

namespace DirtySDK
{

struct ProtoUdpRef;
typedef sockaddr ProtoUdpSender;

ProtoUdpRef *__cdecl ProtoUdpCreate(unsigned int size, int count); // 0x0044F530
int __cdecl ProtoUdpRecv(ProtoUdpRef *ref, void *dest, unsigned int length,
                         ProtoUdpSender *sender); // 0x0044F5C0
int __cdecl ProtoUdpSend(ProtoUdpRef *ref, const char *data, int length,
                         const sockaddr *address);    // 0x0044F660
void __cdecl ProtoUdpUpdate(ProtoUdpRef *ref);        // 0x0044F690
int __cdecl ProtoUdpOpen(ProtoUdpRef *ref, int port); // 0x0044F780
void __cdecl ProtoUdpDestroy(ProtoUdpRef *ref);       // 0x0044F810

} // namespace DirtySDK
