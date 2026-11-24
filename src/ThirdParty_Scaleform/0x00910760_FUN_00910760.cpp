#include "GRefCountBase.h"
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "GFxLoaderTask.h"
#include "GFxLoadProcess.h"
#include "GFxStream.h"
struct ResourceId { unsigned value; ResourceId(unsigned v):value(v) {} ResourceId(const ResourceId& r):value(r.value) {} };
struct GFxImageResourceCreator;
struct GFxLoadProcessOperations : GFxLoadProcess {
 void FUN_0091ED20(ResourceId, GFxImageResourceCreator*);
};
void FUN_0090CDB0(GFxStream*, const char*);
typedef void (__thiscall *V0)(void*);
typedef GFxImageResourceCreator* (__thiscall *V1)(void*, void*);
typedef void (__fastcall *V2)(void*, int);
// Loads JPEG image data and registers the resulting image resource.
// FUNCTION: 0x00910760
void __stdcall FUN_00910760(GFxLoadProcess* p, int unused) {
 GFxStream* s = (GFxStream*)p->unk310;
 if (!s) s = (GFxStream*)&p->stream;
 unsigned short id = s->ReadU16();
 void* jpeg = *(void**)((char*)p->loadStates.p + 0x2c);
 GFxImageResourceCreator* result = 0;
 if (!jpeg) {
  s = (GFxStream*)p->unk310; if (!s) s = (GFxStream*)&p->stream;
  FUN_0090CDB0(s, "Error: Jpeg System is not installed - can't load jpeg image data\n");
 } else {
  s = (GFxStream*)p->unk310; if (!s) s = (GFxStream*)&p->stream;
  s->SyncFileStream();
  void* file = (void*)p->unk2B4;
  if (!file) {
   s = (GFxStream*)p->unk310; if (!s) s = (GFxStream*)&p->stream;
   file = s->GetUnderlyingFile();
   V1 volatile* table = *(V1 volatile**)jpeg;
   result = table[2](jpeg, file);
  } else {
   (*(V0 volatile**)file)[1](file);
   result = (*(V1 volatile**)jpeg)[4](jpeg, file);
  }
 }
 static_cast<GFxLoadProcessOperations*>(p)->FUN_0091ED20(id, result);
 if (result) (*(V2**)((char*)result + 8))[1](result, 0);
}


