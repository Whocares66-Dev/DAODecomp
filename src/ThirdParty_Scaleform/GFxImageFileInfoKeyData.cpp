// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxImageFileInfoKeyData.h"

// From src/ThirdParty_Scaleform/0x0097AD70_FUN_0097AD70.cpp
// FUNCTION: 0x0097AD70
GFxImageFileInfoKeyData::GFxImageFileInfoKeyData(Ref *a, Ref *b, Ref *c) throw()
{
    SetRefCountMode(1);
    pFileInfo = reinterpret_cast<GRefCountBaseImpl *>(a);
    pFileOpener = reinterpret_cast<GRefCountBaseImpl *>(b);
    pImageCreator = reinterpret_cast<GRefCountBaseImpl *>(c);
}

// FUNCTION: 0x0097AF50 GFxImageFileInfoKeyData::`scalar deleting destructor'
