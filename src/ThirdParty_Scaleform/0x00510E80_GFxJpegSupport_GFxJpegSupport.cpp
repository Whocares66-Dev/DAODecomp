#include "../../include/GFxJpegSupport.h"

extern char DAT_00C3FAD8;
void FUN_0041B810(void* value);
// FUNCTION: 0x00510E80
GFxJpegSupport::GFxJpegSupport() : GFxState(GFxState::State_JpegSupport) { FUN_0041B810(&DAT_00C3FAD8); }
