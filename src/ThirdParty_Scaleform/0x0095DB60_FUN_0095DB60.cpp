#include <stddef.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GMemory { public: static void* __stdcall Alloc(unsigned int); };
class GFxShapeWithStyles { public: char data[0x88]; GFxShapeWithStyles(unsigned int) throw(); };
class GFxResourceTypeFlags { public: int unkC; GFxResourceTypeFlags(GFxResource* resource) throw() { _ReadWriteBarrier(); resource->unk4=1; resource->unk8=0; unkC=0x40000; _ReadWriteBarrier(); } };
class GFxShapeCharacterDef : public GFxResource, public GFxResourceTypeFlags { public: virtual int vf08(); GFxShapeWithStyles shape; GFxShapeCharacterDef() throw() : GFxResource(*this), GFxResourceTypeFlags(this), shape(0x1fe2) {} };
class GFxShapeBase { public: virtual ~GFxShapeBase() throw(); char data[0x2c]; GFxShapeBase() throw(); };
class GFxConstShapeNoStyles : public GFxShapeBase { public: int unk30; static void* operator new(size_t n) throw() { return GMemory::Alloc(n); } GFxConstShapeNoStyles() throw() : unk30(0) {} };
class GFxMorphCharacterDef : public GFxShapeCharacterDef { public: GFxConstShapeNoStyles *unk98,*unk9C; int unkA0,unkA4,unkA8,unkAC,unkB0,unkB4,unkB8,unkBC,unkC0,unkC4,unkC8,unkCC,unkD0,unkD4,unkD8; volatile float unkDC; int unkE0; GFxMorphCharacterDef() throw(); };
// Initializes morph shape state and allocates its two endpoint shapes.
// FUNCTION: 0x0095DB60
GFxMorphCharacterDef::GFxMorphCharacterDef() throw() {
 unkA0=0; unkA4=0; unkA8=0; unkAC=0; unkB0=0; unkB4=0; unkB8=0; unkBC=0; unkC0=0; unkC4=0; unkC8=0; unkCC=0; unkD0=0; unkD4=0; unkD8=0;
 unkDC=-1.0f; unkE0=0;
 unk98=new GFxConstShapeNoStyles;
 unk9C=new GFxConstShapeNoStyles;
}


