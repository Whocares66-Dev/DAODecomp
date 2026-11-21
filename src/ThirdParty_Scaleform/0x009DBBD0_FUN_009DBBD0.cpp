#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxLineStyle.h"  // verified class header (tools/adopt.py)

namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct GFxShapeWithStyles { GFxShapeWithStyles(unsigned int) throw(); void* operator new(unsigned int n) throw() { return GMemory::Alloc(n); } int pad[34]; };

extern unsigned int* __fastcall FUN_0094CA60(unsigned int*);
extern void* __fastcall FUN_009CED80(void*);
struct GFxDrawingContext : GRefCountBaseImpl {
    GFxShapeWithStyles* unk10;
    unsigned int unk14[14];
    unsigned int unk4c[10];
    unsigned int unk74[6];
    unsigned char unk8c, unk8d;
    virtual ~GFxDrawingContext() throw();
    GFxDrawingContext() throw();
};
// Initializes the drawing context and its shape and styles.
// FUNCTION: 0x009DBBD0
GFxDrawingContext::GFxDrawingContext() throw() {
    unk10 = new GFxShapeWithStyles(0x1fe2);
    FUN_0094CA60(unk14);
    FUN_009CED80(unk4c);
    ((GFxLineStyle*)unk74)->GFxLineStyle::GFxLineStyle();
    unk8c = 0;
    unk8d = 0;
}





