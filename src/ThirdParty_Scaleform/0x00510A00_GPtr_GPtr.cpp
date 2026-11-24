#include "GFxResource.h"  // verified class header (tools/adopt.py)

class GFxMovieDef : public GFxResource {};
// FUNCTION: 0x00510A00
GPtr<GFxMovieDef>::~GPtr() { if (pObject) pObject->Release(); }
