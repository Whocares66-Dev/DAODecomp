#include "GFxSystemFontResourceKey.h"  // verified class header (tools/adopt.py)
#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(unsigned, void* p) { return p; }
extern int DAT_00C193A0;
// Allocates and wraps a system font resource key.
// FUNCTION: 0x0095EBD0
GFxResourceData* FUN_0095EBD0(GFxResourceData* out, char* a, unsigned b, Ref* c) {
 GFxSystemFontResourceKey* p = (GFxSystemFontResourceKey*)GMemory::Alloc(28);
 if (p) {
  p->unk4 = 0x56471e89; p->unk8 = 0x9fe1234a;
  p = new(p) GFxSystemFontResourceKey(a,b,c);
 } else p = 0;
 ((GFxResourceData::DataInterface*)&DAT_00C193A0)->FUN_009CED30(p);
 ((GFxResourceData::DataInterface**)out)[0] = (GFxResourceData::DataInterface*)&DAT_00C193A0; ((GFxSystemFontResourceKey**)out)[1] = p;
 if (p) ((void (__fastcall *)(GFxSystemFontResourceKey*, int))(*(void***)((char*)p+8))[1])(p, 0);
 return out;
}


