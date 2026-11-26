// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GJPEGSystem_jpeglib.h"

// FUNCTION: 0x0090A930
bool GJPEGInputImpl_jpeglib::IsErrorOccurred() const
{
    return ErrorOccurred;
}
