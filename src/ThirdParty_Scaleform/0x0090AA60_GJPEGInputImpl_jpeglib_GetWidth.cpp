// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GJPEGSystem_jpeglib.h"

// FUNCTION: 0x0090AA60
UInt GJPEGInputImpl_jpeglib::GetWidth() const
{
    return CInfo.output_width;
}
