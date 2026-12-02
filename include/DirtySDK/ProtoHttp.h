#pragma once
// DirtySDK ProtoHttp: HTTP client (ProtoHttpRef is its state block). All
// __cdecl. Read from the exe; the signatures were read from the instructions
// and the call sites (parameter names are descriptive). Functions that take
// values in registers (custom register conventions) cannot be declared in C++;
// they are listed at the end.

namespace DirtySDK
{

struct ProtoHttpRef;

void __cdecl ProtoHttpDestroy(ProtoHttpRef *ref); // 0x00447330
int __cdecl ProtoHttpGet(ProtoHttpRef *ref, const char *url,
                         int head); // 0x00447380; a GET, or HEAD when head is
                                    // non-zero; through ProtoHttpRequest
int __cdecl ProtoHttpPost(ProtoHttpRef *ref, const char *url, const char *data, int size, int flag); // 0x004473A0
int __cdecl ProtoHttpSend(ProtoHttpRef *ref, const char *data,
                          int size);                                                                 // 0x004473F0
void __cdecl ProtoHttpAbort(ProtoHttpRef *ref);                                                      // 0x00447470
int __cdecl ProtoHttpControl(ProtoHttpRef *ref, int select, int value, int value2, const char *ptr); // 0x004474B0
int __cdecl ProtoHttpStatus(ProtoHttpRef *ref, int select, char *buffer,
                            int length); // 0x00447590
int __cdecl ProtoHttpUrlEncodeIntParm(char *dest, int size, const char *name,
                                      int value); // 0x00447730
int __cdecl ProtoHttpUrlEncodeStrParm(char *dest, int size, const char *prefix,
                                      const char *value); // 0x004477C0
ProtoHttpRef *__cdecl ProtoHttpCreate(int size);          // 0x00447960
void __cdecl ProtoHttpUpdate(ProtoHttpRef *ref);          // 0x00447A10
int __cdecl ProtoHttpRecv(ProtoHttpRef *ref, void *out, int min,
                          int max); // 0x00447DA0
int __cdecl ProtoHttpRecvAll(ProtoHttpRef *ref, char *buffer,
                             int size); // 0x00447ED0

// Register-convention functions (arguments in registers, set by their callers;
// not declarable):
//   0x00446A30 ProtoHttpUrlParse (eax)
//   0x00446B60 ProtoHttpCloseConnection (esi)
//   0x00446B90 ProtoHttpResetRequest (esi)
//   0x00446BF0 ProtoHttpFormatRequestHeader (eax,ecx)
//   0x00446D60 ProtoHttpRequest (eax)
//   0x00446F90 ProtoHttpParseHeader (esi)
//   0x004471C0 ProtoHttpNextChunk (esi)
//   0x00447270 ProtoHttpAppendChunk (esi)
//   0x004478A0 ProtoHttpFollowRedirect (esi)

} // namespace DirtySDK
