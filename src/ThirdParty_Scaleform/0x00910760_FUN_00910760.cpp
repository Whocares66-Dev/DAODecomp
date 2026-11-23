#include "GRefCountBase.h"
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
// The loader header declares its own version of the logging base.
#include "GFxLoaderTask.h"
namespace LoaderHeader {
#include "GFxLoadProcess.h"
}
using LoaderHeader::GFxLoadProcess;
#include "GFxStream.h"
struct ResourceId { unsigned value; ResourceId(unsigned v):value(v) {} ResourceId(const ResourceId& r):value(r.value) {} };
struct GFxImageResourceCreator;
struct GFxStreamOperations : GFxStream {
 bool FUN_00915C40(int);
};
struct GFxLoadProcessOperations : GFxLoadProcess {
 void FUN_0091ED20(ResourceId, GFxImageResourceCreator*);
};
void FUN_0090CDB0(GFxStream*, const char*);
void __fastcall FUN_00915D30(GFxStream*);
typedef void (__thiscall *V0)(void*);
typedef GFxImageResourceCreator* (__thiscall *V1)(void*, void*);
typedef void (__fastcall *V2)(void*, int);
// Loads JPEG image data and registers the resulting image resource.
// FUNCTION: 0x00910760
void __stdcall FUN_00910760(GFxLoadProcess* p, int unused) {
 GFxStream* s = (GFxStream*)p->unk310;
 if (!s) s = (GFxStream*)&p->stream;
 ((unsigned char*)&s->unk14)[1] = 0;
 if (s->unk2C - s->unk28 < 2) static_cast<GFxStreamOperations*>(s)->FUN_00915C40(2);
 unsigned short id = ((unsigned char*)s->unk34)[s->unk28+1] << 8; id |= ((unsigned char*)s->unk34)[s->unk28]; s->unk28 += 2;
 void* jpeg = *(void**)((char*)p->loadStates.p + 0x2c);
 GFxImageResourceCreator* result = 0;
 if (!jpeg) {
  s = (GFxStream*)p->unk310; if (!s) s = (GFxStream*)&p->stream;
  FUN_0090CDB0(s, "Error: Jpeg System is not installed - can't load jpeg image data\n");
 } else {
  s = (GFxStream*)p->unk310; if (!s) s = (GFxStream*)&p->stream;
  FUN_00915D30(s);
  void* file = (void*)p->unk2B4;
  if (!file) {
   s = (GFxStream*)p->unk310; if (!s) s = (GFxStream*)&p->stream;
   FUN_00915D30(s);
   V1 volatile* table = *(V1 volatile**)jpeg;
   file = s->unk10;
   result = table[2](jpeg, file);
  } else {
   (*(V0 volatile**)file)[1](file);
   result = (*(V1 volatile**)jpeg)[4](jpeg, file);
  }
 }
 static_cast<GFxLoadProcessOperations*>(p)->FUN_0091ED20(id, result);
 if (result) (*(V2**)((char*)result + 8))[1](result, 0);
}


