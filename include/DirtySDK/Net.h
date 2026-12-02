#pragma once
// DirtySDK network library core: tick counters, critical sections, the idle
// list and the library thread. All __cdecl. Read from the exe; the signatures
// were read from the instructions and the call sites (parameter names are
// descriptive). Functions that take values in registers (custom register
// conventions) cannot be declared in C++; they are listed at the end.

namespace DirtySDK
{

struct NetCrit;

typedef void(__cdecl *NetIdleCallback)(void *);

void __cdecl NetLibIdleThread();                           // 0x00444980
unsigned int __cdecl NetTickQpc();                         // 0x004449C0
unsigned int __cdecl NetTick();                            // 0x004449F0
void __cdecl NetCritInit(NetCrit *crit, const char *name); // 0x00444A00
void __cdecl NetCritKill(NetCrit *crit);                   // 0x00444A30
int __cdecl NetCritTry(NetCrit *crit);                     // 0x00444A50
void __cdecl NetCritEnter(NetCrit *crit);                  // 0x00444AA0; a null crit is the library-wide lock
void __cdecl NetCritLeave(NetCrit *crit);                  // 0x00444B30
void __cdecl NetLibCreate(int priority);                   // 0x00444B70
void __cdecl NetLibDestroy();                              // 0x00444C60
void __cdecl NetIdleReset();                               // 0x0044C0C0
void __cdecl NetIdleAdd(NetIdleCallback proc, void *ref);  // 0x0044C0D0
void __cdecl NetIdleDel(NetIdleCallback proc, void *ref);  // 0x0044C100
void __cdecl NetIdleSync();                                // 0x0044C160
void __cdecl NetIdleCall();                                // 0x0044C180
void __cdecl DirtyMemGroupEnter(int group);                // 0x0044C230
void __cdecl DirtyMemGroupLeave();                         // 0x0044C250
int __cdecl DirtyMemGroupQuery();                          // 0x0044C270

} // namespace DirtySDK
