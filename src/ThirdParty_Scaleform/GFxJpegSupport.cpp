#include "GFxJpegSupport.h"
#include "gfx/GJPEGUtil.h"

extern char DAT_00C3FAD8;

void FUN_0041B810(void* value);

// FUNCTION: 0x00510E80
GFxJpegSupport::GFxJpegSupport() : GFxState(GFxState::State_JpegSupport) { FUN_0041B810(&DAT_00C3FAD8); }

// Forwards SWF JPEG2 header-only decoder creation to GJPEGInput::CreateSwfJpeg2HeaderOnly.
// FUNCTION: 0x0090CB10
GJPEGInput* GFxJpegSupport::CreateSwfJpeg2HeaderOnly(GFile* pin)
{
    return GJPEGInput::CreateSwfJpeg2HeaderOnly(pin);
}
