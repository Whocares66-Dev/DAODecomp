#include "GFxState.h"  // verified class header (tools/adopt.py)

class GFxJpegSupport : public GFxState { public: virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); GFxJpegSupport(); };
void FUN_0041B810(void* value);
// FUNCTION: 0x00510E80
GFxJpegSupport::GFxJpegSupport() : GFxState(GFxState::State_JpegSupport) { FUN_0041B810((void*)0x00C3FAD8); }
