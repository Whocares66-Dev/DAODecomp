namespace DirtySDK {
struct NetCrit;
struct Socket { Socket* next; Socket* closedNext; char pad[0x3c]; unsigned last; unsigned interval; void* user; void (__cdecl *callback)(Socket*, int, void*); };
struct SocketState { Socket* sockets; Socket* closed; char pad[0x1044]; unsigned value; };
unsigned __cdecl NetTick();
void __cdecl NetCritEnter(NetCrit*);
void __cdecl NetCritLeave(NetCrit*);
}
namespace FESL { void Free(void*, unsigned, unsigned); }
namespace DirtySDK {
// FUNCTION: 0x00448660
void SocketIdle(SocketState* state) {
 unsigned now = NetTick();
 NetCritEnter(0);
 for (Socket* s = state->sockets; s; s = s->next) {
  if (s->interval && s->callback && s->last != (unsigned)-1 && now - s->last > s->interval) {
   s->last = -1;
   s->callback(s, 0, s->user);
   now = NetTick();
   s->last = now;
  }
 }
 Socket* s = state->closed;
 while (s) {
  state->closed = s->closedNext;
  FESL::Free(s, 0x64736f63, state->value);
  s = state->closed;
 }
 NetCritLeave(0);
}
}



