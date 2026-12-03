#pragma once
// DirtySDK TelemApi: the telemetry client (event ring, authorisation, send).
// __cdecl unless marked. Read from the exe; the signatures were read from the
// instructions and the call sites (parameter names are descriptive). Functions
// that take values in registers (custom register conventions) cannot be declared
// in C++; they are listed at the end.

namespace DirtySDK
{

struct TelemApiRef;
struct TelemRecord;

int __fastcall TelemApiEventCount(TelemApiRef *ref);             // 0x00444FB0; ring in ecx
void __cdecl TelemApiCheckCountryList(TelemApiRef *ref);         // 0x004450C0
int __fastcall TelemApiIsEnabled(TelemApiRef *ref);              // 0x00445140; ref in ecx
TelemApiRef *__cdecl TelemApiCreate(int ringSize, int userData); // 0x00445170
int __cdecl TelemApiAuthorize(TelemApiRef *ref,
                              const char *grant); // 0x00445230
int __cdecl TelemApiStart(TelemApiRef *ref);      // 0x004452F0
int __cdecl TelemApiStatus(TelemApiRef *ref, int selector, char *out,
                           int size); // 0x00445330
int __cdecl TelemApiControl(TelemApiRef *ref, int selector, int value,
                            const char *text); // 0x00445460
TelemRecord *__cdecl TelemApiRingPop(TelemApiRef *ref,
                                     TelemRecord *out); // 0x004455C0
int __cdecl TelemApiRingPush(TelemApiRef *ref,
                             const TelemRecord *record); // 0x00445660
void __cdecl TelemApiEvent(TelemApiRef *ref, int type, int value,
                           const char *text);   // 0x00445A70
void __cdecl TelemApiUpdate(TelemApiRef *ref);  // 0x00445900
void __cdecl TelemApiStop(TelemApiRef *ref);    // 0x00445C70
void __cdecl TelemApiDestroy(TelemApiRef *ref); // 0x00445CC0

// Register-convention functions (arguments in registers, set by their callers;
// not declarable):
//   0x00444F90 TelemApiCallCallback (edx,eax)
//   0x00444FF0 TelemApiFilterAllows (eax,edi)
//   0x00445050 TelemApiSend (esi)
//   0x00445760 TelemApiFlushEvents (eax)

} // namespace DirtySDK
