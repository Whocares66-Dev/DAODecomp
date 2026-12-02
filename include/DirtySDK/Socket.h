#pragma once
// DirtySDK Socket: the winsock layer (socket records, the receive thread,
// address helpers). All __cdecl. Read from the exe; the signatures were read
// from the instructions and the call sites (parameter names are descriptive).
// Functions that take values in registers (custom register conventions) cannot be
// declared in C++; they are listed at the end.

struct sockaddr;

namespace DirtySDK
{

struct SocketState;
struct SocketRec;
struct SocketLookupRec;

void __cdecl SocketIdle(SocketState *state);                       // 0x00448660
void __cdecl SocketRecvThread();                                   // 0x00448850; thread routine started by
                                                                   // SocketCreate; plain ret
unsigned int __cdecl SocketCreate(int priority);                   // 0x00448A10
SocketRec *__cdecl SocketOpen(int family, int type, int protocol); // 0x00448B40
void __cdecl SocketClose(SocketRec *sock);                         // 0x00448C20
int __cdecl SocketBind(SocketRec *sock, const sockaddr *name,
                       int nameLength); // 0x00448C40
int __cdecl SocketConnect(SocketRec *sock, const sockaddr *name,
                          int nameLength); // 0x00448D80
SocketRec *__cdecl SocketAccept(SocketRec *sock, sockaddr *name,
                                int *nameLength); // 0x00448E30
int __cdecl SocketSendto(SocketRec *sock, const char *buffer, int length, int flags, const sockaddr *to,
                         int toLength); // 0x00448E90
int __cdecl SocketRecvfrom(SocketRec *sock, char *buffer, int length, int flags, sockaddr *from,
                           int *fromLength); // 0x00448F60
int __cdecl SocketInfo(SocketRec *sock, int selector, int value, void *buffer,
                       int length);                                                             // 0x004490E0
int __cdecl SocketControl(SocketRec *sock, int selector, int value, void *buffer, void *extra); // 0x004493B0
void __cdecl SocketLookupFree(SocketLookupRec *lookup);                                         // 0x00449BE0
int __cdecl SocketLookupThread(SocketLookupRec *lookup);                                        // 0x00449C20
SocketLookupRec *__cdecl SocketLookup(const char *name,
                                      int timeout); // 0x00449CA0; also reached through the thunk
                                                    // 0x00447F50 (jmp 0x00449CA0)
int __cdecl SocketGetLocalAddress(sockaddr *out, int outLength, sockaddr *dest,
                                  int destLength); // 0x00449DD0
int __cdecl SocketDestroy(int flags);              // 0x00449FB0
int __cdecl SocketParseDottedQuad(unsigned char *record,
                                  const char *text); // 0x0044A110
char *__cdecl SocketFormatDottedQuad(const unsigned char *addr, char *buffer,
                                     int length);         // 0x0044A180
unsigned short __cdecl SocketHtons(unsigned short value); // 0x0044A3E0
unsigned int __cdecl SocketHtonl(unsigned int value);     // 0x0044A3F0
unsigned short __cdecl SocketNtohs(unsigned short value); // 0x0044A410
unsigned int __cdecl SocketNtohl(unsigned int value);     // 0x0044A430
char *__cdecl SocketInAddrGetText(unsigned int address);  // 0x0044A460

// Register-convention functions (arguments in registers, set by their callers;
// not declarable):
//   0x004481D0 SocketWildcardMatch (edi,eax)
//   0x004482D0 SocketFindNameMapEntry (ebx)
//   0x00448310 SocketTranslateAddress (edi,esi)
//   0x00448410 SocketTranslateError (eax,ecx)
//   0x00448480 SocketOpenFromHandle (eax)
//   0x00448570 SocketCloseInternal (esi)
//   0x00448710 SocketRecvDone (esi)
//   0x00448770 SocketRecvPost (eax)

} // namespace DirtySDK
