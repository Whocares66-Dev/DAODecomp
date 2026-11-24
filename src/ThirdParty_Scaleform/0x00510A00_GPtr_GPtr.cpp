#include "GFxResource.h"  // verified class header (tools/adopt.py)

class GFxMovieDef : public GFxResource {};

// GPtr's destructor is the SDK template's inline member; the game has this out-of-line copy for GFxMovieDef. The
// helper destroys one with inlining off, so this file emits it for the check.
// FUNCTION: 0x00510A00 GPtr<GFxMovieDef>::~GPtr
#pragma inline_depth(0)
void DestroyMovieDefPtr(GPtr<GFxMovieDef>* p) { p->~GPtr<GFxMovieDef>(); }
#pragma inline_depth()
