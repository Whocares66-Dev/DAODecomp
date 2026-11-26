// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxJpegSupport.h"
#include "gfx/GImage.h"

// Forwards JPEG image loading to GImage::ReadJpeg.
// FUNCTION: 0x0090CB00
GImage* GFxJpegSupport::ReadJpeg(GFile* pin)
{
    return GImage::ReadJpeg(pin);
}
