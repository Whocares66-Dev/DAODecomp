#include "GFxJpegSupport.h"
#include "gfx/GJPEGUtil.h"

// Forwards SWF JPEG2 header-only decoder creation to GJPEGInput::CreateSwfJpeg2HeaderOnly.
// FUNCTION: 0x0090CB10
GJPEGInput* GFxJpegSupport::CreateSwfJpeg2HeaderOnly(GFile* pin)
{
    return GJPEGInput::CreateSwfJpeg2HeaderOnly(pin);
}
