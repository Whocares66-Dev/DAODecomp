#include <windows.h>
#include <string.h>
namespace FESL { void* Alloc(unsigned, unsigned, int); }
namespace Physics { int ToNxEnum(); }
namespace DirtySDK {
struct SocketState { char pad[0x104c]; int unk104C; };
extern SocketState* g_socketState;
struct Name64 { int data[16]; };
struct Lookup { int status; unsigned addr; int (*done)(); void (*freefn)(Lookup*); char name[64]; int unk50; int owner; int unk58; };
void SocketLookupFree(Lookup*);
DWORD WINAPI SocketLookupThread(void*);
__forceinline void parse(Lookup* result, const char* name) {
 for (int i=0; i<4; ++i) {
  unsigned value=0;
  while (*name >= '0' && *name <= '9') { value = value*10 + (*name & 15); ++name; }
  if (*name != (i < 3 ? '.' : 0) || (int)value > 255) { result->status=-2; result->addr=0; return; }
  result->addr = (result->addr << 8) | value;
  ++name;
  result->status=1;
 }
}
// FUNCTION: 0x00449CA0
Lookup* SocketLookup(const char* name, int timeout) {
 if (timeout < 0) return 0;
 Lookup* result = (Lookup*)FESL::Alloc(0x5c, 0x64736f63, g_socketState->unk104C);
 memset(result, 0, 0x5c);
 result->done = Physics::ToNxEnum;
 result->freefn = SocketLookupFree;
 const char* p = name;
 while (*p && (*p == '.' || (*p >= '0' && *p <= '9'))) ++p;
 if (!*p) {
 parse(result, name);
 result->owner=1;
 return result;
 }
 *(Name64*)result->name = *(const Name64*)name;
 result->name[63] = 0;
 HANDLE thread = CreateThread(0, 0, SocketLookupThread, result, 0, (DWORD*)&timeout);
 if (thread) CloseHandle(thread);
 return result;
}
}



