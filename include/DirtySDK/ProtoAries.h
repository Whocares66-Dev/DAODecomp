#pragma once
// DirtySDK ProtoAries: the Aries message protocol over ProtoSSL/sockets, with its signing and RC4 layer. All __cdecl.
// Read from the exe; the signatures were read from the instructions and the call sites (parameter names are descriptive).
// Functions that take values in registers (LTCG register conventions) cannot be declared in C++; they are listed at the end.

namespace DirtySDK {

struct ProtoAriesRef;
struct ProtoAriesSecureState;

ProtoAriesRef* __cdecl ProtoAriesCreate(int size); // 0x00446090
void __cdecl ProtoAriesDestroy(ProtoAriesRef* ref); // 0x00446110
int __cdecl ProtoAriesStatus(ProtoAriesRef* ref, int select, void* buffer, int length); // 0x00446140
int __cdecl ProtoAriesClose(ProtoAriesRef* ref); // 0x00446220
void __cdecl ProtoAriesSecure(ProtoAriesRef* ref, int value); // 0x00446260
void __cdecl ProtoAriesUpdate(ProtoAriesRef* ref); // 0x00446280
int __cdecl ProtoAriesSend(ProtoAriesRef* ref, int type, int subtype, const char* data, int length); // 0x00446710
int __cdecl ProtoAriesPeek(ProtoAriesRef* ref, unsigned int* type, unsigned int* subtype, const char** payload); // 0x00446820
int __cdecl ProtoAriesRecv(ProtoAriesRef* ref, unsigned int* type, unsigned int* subtype, void* out, int size); // 0x004468E0
int __cdecl ProtoAriesConnect(ProtoAriesRef* ref, const char* name, unsigned int address, unsigned short port); // 0x00446940
int __cdecl ProtoAriesGetSecureState(const unsigned int* key, unsigned int* keyOut, unsigned int* ticketOut); // 0x0044ED70
int __cdecl ProtoAriesSecureInit(ProtoAriesSecureState* state, const unsigned char* key); // 0x0044EDB0
void __cdecl ProtoAriesSecureDecrypt(ProtoAriesSecureState* state, void* data, int length); // 0x0044EE00
int __cdecl ProtoAriesSecureVerify(ProtoAriesSecureState* state, unsigned char* data, int size); // 0x0044EE30
int __cdecl ProtoAriesSecureStrip(ProtoAriesSecureState* state, int length); // 0x0044EF40
int __cdecl ProtoAriesSecureGrow(ProtoAriesSecureState* state, int length); // 0x0044EF70
int __cdecl ProtoAriesSecureSign(ProtoAriesSecureState* state, const void* message, int capacity); // 0x0044EF90
void __cdecl ProtoAriesSecureEncrypt(ProtoAriesSecureState* state); // 0x0044EFF0

// Register-convention functions (arguments in registers, set by their callers; not declarable):
//   0x00446010 ProtoAriesCompactSendBuffer (edi)

}
