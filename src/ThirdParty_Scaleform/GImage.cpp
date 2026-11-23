#include "GRefCountImpl.h"
#include "../../include/GImage.h"

void __fastcall FUN_00419CF0(GImageBase*);

unsigned __stdcall FUN_004193C0(unsigned, unsigned);

unsigned __stdcall FUN_00419970(unsigned, unsigned, unsigned);

namespace GMemory {
void* __stdcall Alloc(unsigned);
}

namespace GMemory {
void __stdcall Free(void* ptr) throw();
}

namespace GMemory {
void* __stdcall Alloc(unsigned int);
}

// From src/ThirdParty_Scaleform/0x00407CD0_GImage_GImage.cpp
// FUNCTION: 0x00407CD0
GImage::GImage(const GImageBase& other) : GImageBase(other) {}

// From src/ThirdParty_Scaleform/0x00407D90_GImage_GImage.cpp
// FUNCTION: 0x00407D90
GImage::GImage(const GImage& other) : GImageBase(other) {}

// From src/ThirdParty_Scaleform/0x00419E20_GImage_GImage.cpp
// FUNCTION: 0x00419E20
GImage::GImage()
{
 unk10=0; unk1C=0; unk18=0; unk14=0; unk20=0; unk24=0; unk28=1;
}

// From src/ThirdParty_Scaleform/0x00419E60_GImage_GImage.cpp
// FUNCTION: 0x00419E60
GImage::GImage(int format, unsigned width, unsigned height) throw() {

 unk1C = FUN_004193C0(format, width);
 unk24 = FUN_00419970(format, width, height);
 unk20 = GMemory::Alloc(unk24);
 if (unk20) {
  unk10 = format; unk14 = width; unk18 = height;
  memset(unk20, 0, unk24);
 } else FUN_00419CF0((GImageBase*)&unk10);
 unk28 = 1;
}

// From src/ThirdParty_Scaleform/0x00419EF0_GImage_GImage.cpp
// FUNCTION: 0x00419EF0
GImage::~GImage() { if (unk20) GMemory::Free(unk20); unk2C.Clear(); }

// From src/ThirdParty_Scaleform/0x00419F20_GImage_Create.cpp
// FUNCTION: 0x00419F20
GImage* __stdcall GImage::Create(int format, unsigned width, unsigned height)
{
    GImage* p = new GImage(format, width, height);
    if (!p->unk20 || !width || !height) {
        p->referenceOps->release(p, 0);
        p = 0;
    }
    return p;
}


