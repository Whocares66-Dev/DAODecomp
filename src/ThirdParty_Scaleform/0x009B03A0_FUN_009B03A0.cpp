#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)

class ScaleformWrapper { public: void FUN_0099ED30(int); };
class GMemory { public: static void __stdcall Free(void*); };
struct Ref { int unk0; ScaleformWrapper* unk4; int unk8; struct Shared* unkC; int unk10; GFxResource* unk14; GFxResource* unk18; };
struct Shared { int unk0, unk4; LONG unk8; };
struct Entry { short unk0, unk2, unk4; unsigned short flags; };
struct Object { int unk0, unk4; void** unk8; };
// Releases resources described by the flag entries and advances the accompanying pointers.
// FUNCTION: 0x009B03A0
void FUN_009B03A0(Entry* entries, unsigned count, void** values) {
 if (count > 0) {
  unsigned short* flagPtr = &entries->flags;
  unsigned remaining = count;
  do {
   unsigned short flags = *flagPtr;
   unsigned char bit14 = (unsigned char)(flags >> 14);
   if (bit14 & 1) {
    unsigned char bit13 = (unsigned char)(flags >> 13);
    if (bit13 & 1) {
     Ref* p = (Ref*)*values;
     if (--p->unk0 == 0) {
      if (p->unk4) p->unk4->FUN_0099ED30((int)p);
      if (p->unk18) p->unk18->Release();
      if (p->unk14) p->unk14->Release();
      Shared* s = p->unkC;
      if (InterlockedExchangeAdd(&s->unk8, -1) - 1 == 0) GMemory::Free(s);
      GMemory::Free(p);
     }
     ++values;
    }
    flags = *flagPtr;
    unsigned char bit12 = (unsigned char)(flags >> 12);
    if (bit12 & 1) ++values;
    unsigned char bit11 = (unsigned char)(flags >> 11);
    if (bit11 & 1) {
     Object* p = (Object*)*values;
     ((void (__fastcall *)(Object*, int))p->unk8[1])(p, 0);
     ++values;
    }
   }
   flagPtr += 4;
  } while (--remaining);
 }
}



