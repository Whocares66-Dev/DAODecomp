#include <windows.h>
class GFxResource { public: void Release(); };
class GMemory { public: static void __stdcall Free(void*); };
struct RefData { int unk0, unk4; LONG refs; };
struct Args { int type; RefData* first; RefData* second; };
unsigned __fastcall FUN_0090EEA0(void*);
GFxResource* __cdecl FUN_009145A0(void*, Args*, void*, int);
class GFxMoviePreloadTask {
public:
 char pad0[0x18]; void* unk18; void* unk1C; RefData* unk20; RefData* unk24; RefData* unk28; GFxResource* unk2C; LONG unk30;
 void FUN_009521F0();
};
// Loads a resource using the preferred or fallback reference and marks the task complete.
// FUNCTION: 0x009521F0
void GFxMoviePreloadTask::FUN_009521F0() {
 if (FUN_0090EEA0(&unk28) > 0) {
  Args a; a.first = unk28; a.type = 3; InterlockedExchangeAdd(&a.first->refs, 1);
  a.second = unk20; InterlockedExchangeAdd(&a.second->refs, 1);
  void* x = unk18; GFxResource* r = FUN_009145A0(x, &a, unk1C, 0);
  if (unk2C) unk2C->Release();
  unk2C = r;
  RefData* p = a.second; if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
  p = a.first; if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
 }
 if (!unk2C) {
  Args a; a.first = unk24; a.type = 3; InterlockedExchangeAdd(&a.first->refs, 1);
  a.second = unk20; InterlockedExchangeAdd(&a.second->refs, 1);
  void* x = unk18; GFxResource* r = FUN_009145A0(x, &a, unk1C, 0);
  if (unk2C) unk2C->Release();
  unk2C = r;
  RefData* p = a.second; if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
  p = a.first; if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
 }
 InterlockedExchange(&unk30, 1);
}


