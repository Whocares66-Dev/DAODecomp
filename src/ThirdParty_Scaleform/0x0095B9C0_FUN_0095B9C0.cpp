#include "GFxConstShapeCharacterDef.h"  // verified class header (tools/adopt.py)
struct GFxGenericCharacter;
struct GenericCharacterLogArg {
    int value;
    GenericCharacterLogArg(const GenericCharacterLogArg& o) { value = o.value; }
};
struct GFxGenericCharacter { int pad; unsigned a; unsigned b; GFxGenericCharacter* GFxGenericCharacter_ctor(GFxConstShapeCharacterDef*, int, GenericCharacterLogArg); };
// FUNCTION: 0x0095B9C0
GFxGenericCharacter* __fastcall FUN_0095B9C0(GFxConstShapeCharacterDef* self, void*, int a, GenericCharacterLogArg log, int unused) {
    GFxGenericCharacter* p = (GFxGenericCharacter*)GMemory::Alloc(0x70);
    if (p) {
        p->a = 0x56471e89;
        p->b = 0x9fe1234a;
        return p->GFxGenericCharacter_ctor(self, a, log);
    }
    return 0;
}
