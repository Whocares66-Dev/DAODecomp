#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GFxShapeBase { public: virtual ~GFxShapeBase() throw(); volatile float unk04,unk08,unk0C,unk10; volatile int unk14; volatile long unk18; volatile int unk1C,unk20,unk24,unk28; char unk2C,unk2D; GFxShapeBase() throw(); };
struct Target { int unk0,unk4; unsigned short unk8,unkA; Target(unsigned short) throw(); };
class GFxShapeNoStyles : public GFxShapeBase { public: Target data; int unk3C,unk40,unk44; unsigned short unk48; GFxShapeNoStyles(unsigned int); };
class GFxShapeWithStyles : public GFxShapeNoStyles { public: int unk4C; Target styles; int unk5C,unk60,unk64,unk68,unk6C,unk70; volatile float unk74,unk78,unk7C,unk80,unk84; GFxShapeWithStyles(unsigned int); };
// Initializes a shape with its style storage and default bounds.
// FUNCTION: 0x0094CD30
GFxShapeWithStyles::GFxShapeWithStyles(unsigned int value) : GFxShapeNoStyles(value), styles(0x1fe2) {
    unk5C=0; unk60=0; unk64=0; unk68=0; unk6C=0; unk70=0;
    unk74=100.0f; _ReadWriteBarrier(); unk2C |= 0xc0; unk4C=0;
    unk78=0; unk7C=0; unk80=0; unk84=0;
}

