#pragma once
// DirtySDK ProtoAries: the Aries message protocol over ProtoSSL/sockets, with
// its signing and RC4 layer. All __cdecl. Read from the exe; the signatures
// were read from the instructions and the call sites (parameter names are
// descriptive). Functions that take values in registers (custom register
// conventions) cannot be declared in C++; they are listed at the end.

namespace DirtySDK
{

struct ProtoAriesRef;
struct ProtoAriesSecureState;

ProtoAriesRef *__cdecl ProtoAriesCreate(int size);  // 0x00446090
void __cdecl ProtoAriesDestroy(ProtoAriesRef *ref); // 0x00446110
int __cdecl ProtoAriesStatus(ProtoAriesRef *ref, int select, void *buffer,
                             int length);                                                            // 0x00446140
int __cdecl ProtoAriesClose(ProtoAriesRef *ref);                                                     // 0x00446220
void __cdecl ProtoAriesSecure(ProtoAriesRef *ref, int value);                                        // 0x00446260
void __cdecl ProtoAriesUpdate(ProtoAriesRef *ref);                                                   // 0x00446280
int __cdecl ProtoAriesSend(ProtoAriesRef *ref, int type, int subtype, const char *data, int length); // 0x00446710
int __cdecl ProtoAriesPeek(ProtoAriesRef *ref, unsigned int *type, unsigned int *subtype,
                           const char **payload); // 0x00446820
int __cdecl ProtoAriesRecv(ProtoAriesRef *ref, unsigned int *type, unsigned int *subtype, void *out,
                           int size);                                                                // 0x004468E0
int __cdecl ProtoAriesConnect(ProtoAriesRef *ref, const char *name, unsigned int address, int port); // 0x00446940

// Register-convention functions (arguments in registers, set by their callers;
// not declarable):
//   0x00446010 ProtoAriesCompactSendBuffer (edi)

} // namespace DirtySDK
