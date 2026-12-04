#pragma once
// DirtySDK NetConn: the connection manager (startup, status, MAC address, the
// idle callback list). All __cdecl. Read from the exe; the signatures were read
// from the instructions and the call sites (parameter names are descriptive).
// Functions that take values in registers (custom register conventions) cannot be
// declared in C++; they are listed at the end.

namespace DirtySDK
{

typedef void(__cdecl *NetConnIdleCallback)(void *, unsigned int);

int __cdecl NetConnGetMacAddressNetbios(unsigned char *buffer);                 // 0x00444CC0
unsigned int __cdecl NetConnStartup(const char *params);                        // 0x00444D80
int __cdecl NetConnConnect(const void *config, const char *options, int flags); // 0x00444DE0
int __cdecl NetConnDisconnect();                                                // 0x00444E20
int __cdecl NetConnStatus(int selector, int value, void *buffer,
                          int length);                           // 0x00444E40
int __cdecl NetConnShutdown(unsigned int shutdownFlags);         // 0x00444F20
char *__cdecl NetConnGetMacAddressString();                      // 0x00447F60
int __cdecl NetConnIdleAdd(NetConnIdleCallback proc, void *ref); // 0x00448090
int __cdecl NetConnIdleDel(NetConnIdleCallback proc, void *ref); // 0x004480E0
void __cdecl NetConnIdle();                                      // 0x00448130
void __cdecl NetConnIdleReset();                                 // 0x004481B0
unsigned int __cdecl NetConnQueryLocalAddress();                 // 0x0044A080

} // namespace DirtySDK
