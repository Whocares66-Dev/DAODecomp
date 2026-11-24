// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GRefCountImpl.h"
#include "../../include/GImage.h"

void __fastcall FUN_00419CF0(GImageBase*);

unsigned __stdcall FUN_004193C0(unsigned, unsigned);

unsigned __stdcall FUN_00419970(unsigned, unsigned, unsigned);




// From src/ThirdParty_Scaleform/0x00419E20_GImage_GImage.cpp
// FUNCTION: 0x00419E20
GImage::GImage()
{
 Format=Image_None; Pitch=0; Height=0; Width=0; pData=0; DataSize=0; MipMapCount=1;
}

// From src/ThirdParty_Scaleform/0x00419E60_GImage_GImage.cpp
// FUNCTION: 0x00419E60
GImage::GImage(ImageFormat format, UInt32 width, UInt32 height) throw() {

 Pitch = FUN_004193C0(format, width);
 DataSize = FUN_00419970(format, width, height);
 pData = (UByte*)GMemory::Alloc(DataSize);
 if (pData) {
  Format = format; Width = width; Height = height;
  memset(pData, 0, DataSize);
 } else FUN_00419CF0((GImageBase*)this);
 MipMapCount = 1;
}

// From src/ThirdParty_Scaleform/0x00419EF0_GImage_GImage.cpp
// FUNCTION: 0x00419EF0
GImage::~GImage() { if (pData) GMemory::Free(pData); }

// From src/ThirdParty_Scaleform/0x00419F20_GImage_Create.cpp
// FUNCTION: 0x00419F20
GImage* __stdcall GImage::Create(ImageFormat format, UInt32 width, UInt32 height)
{
    GImage* p = new GImage(format, width, height);
    if (!p->pData || !width || !height) {
        p->pRefCountImpl->pRelease(p, 0);
        p = 0;
    }
    return p;
}


