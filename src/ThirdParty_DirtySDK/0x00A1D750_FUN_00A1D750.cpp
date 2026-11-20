#include <string.h>
struct ProtoHttpRef;
typedef void (*Callback)();
struct State { ProtoHttpRef* http; void* other; int group; char name[0x100]; char pad[0x62e60-0x10c]; int unk62E60; char pad2[8]; int unk62E6C; int unk62E70; Callback callback; void* context; int unk62E7C; char pad3[0x836e4-0x62e80]; };
namespace FESL { void* Alloc(unsigned, unsigned, unsigned); void Free(void*, unsigned, unsigned); }
namespace DirtySDK { int DirtyMemGroupQuery(); ProtoHttpRef* ProtoHttpCreate(int); int ProtoHttpControl(ProtoHttpRef*, int, int, int, void*); char* ds_strnzcpy(char*,const char*,size_t); void NetConnIdleAdd(void (*)(void*), void*); }
void* FUN_00A1DFE0();
void FUN_00A1D5F0(void*);
namespace Stub { void NoOp(); }
// Allocates and initializes the DirtySDK state and registers its idle callback.
// FUNCTION: 0x00A1D750
State* FUN_00A1D750(const char* name, Callback callback, void* context) {
 int group = DirtySDK::DirtyMemGroupQuery();
 if (!name) return 0;
 State* p = (State*)FESL::Alloc(0x836e4, 0x6c636b72, group);
 if (!p) return 0;
 {
  memset(p, 0, 0x836e4);
  p->group = group;
  p->unk62E7C = 0x1000;
  p->unk62E60 = -1;
  p->http = DirtySDK::ProtoHttpCreate(0x1000);
  if (!p->http) { FESL::Free(p, 0x6c636b72, p->group); return 0; }
  {
   p->other = FUN_00A1DFE0();
   if (!p->other) { FESL::Free(p, 0x6c636b72, p->group); return 0; }
   {
    p->unk62E6C = 2;
    DirtySDK::ProtoHttpControl(p->http, 0x74696d65, 60000, 0, 0);
    if (!callback) callback = Stub::NoOp;
    p->callback = callback;
    p->context = context;
    DirtySDK::ds_strnzcpy(p->name, name, 0x100);
    DirtySDK::NetConnIdleAdd(FUN_00A1D5F0, p);
    return p;
   }
  }
 }
 return 0;
}
