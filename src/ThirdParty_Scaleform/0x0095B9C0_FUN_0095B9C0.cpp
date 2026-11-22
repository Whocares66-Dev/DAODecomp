#include "GFxConstShapeCharacterDef.h"  // verified class header (tools/adopt.py)
struct GFxGenericCharacter;
struct GFxLogConstants {
    int value;
    GFxLogConstants(const GFxLogConstants& o) { value = o.value; }
};
struct GFxGenericCharacter { int pad; unsigned a; unsigned b; GFxGenericCharacter* GFxGenericCharacter_ctor(GFxConstShapeCharacterDef*, int, GFxLogConstants); };
// FUNCTION: 0x0095B9C0
GFxGenericCharacter* __fastcall FUN_0095B9C0(GFxConstShapeCharacterDef* self, void*, int a, GFxLogConstants log, int unused) {
    GFxGenericCharacter* p = (GFxGenericCharacter*)GMemory::Alloc(0x70);
    if (p) {
        p->a = 0x56471e89;
        p->b = 0x9fe1234a;
        return p->GFxGenericCharacter_ctor(self, a, log);
    }
    return 0;
}
