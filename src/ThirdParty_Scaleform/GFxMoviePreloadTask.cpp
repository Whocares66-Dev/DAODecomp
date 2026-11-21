#include "../../include/GFxMoviePreloadTask.h"

class GMemory { public: static void __stdcall Free(void*); };

struct Args { int type; RefData* first; RefData* second; };

unsigned __fastcall FUN_0090EEA0(void*);

GFxResource* __cdecl FUN_009145A0(void*, Args*, void*, int);

// From src/ThirdParty_Scaleform/0x009521F0_FUN_009521F0.cpp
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

#include <new>
void ConstructGFxMoviePreloadTask(void* memory) { new (memory) GFxMoviePreloadTask; }
