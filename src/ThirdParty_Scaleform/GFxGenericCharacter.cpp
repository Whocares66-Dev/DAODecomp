// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxCharacterDef.h"

// FUNCTION: 0x0097B680
bool GFxGenericCharacter::PointTestLocal(const GPointF &point,
                                         UInt8 hitTestMask) const {
  return pDef->DefPointTestLocal(point, (hitTestMask & 1) != 0, this);
}
