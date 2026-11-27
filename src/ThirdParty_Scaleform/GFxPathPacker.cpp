// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShape.h"
#include "gfx/GFunctions.h"

static __forceinline UInt SignedCoordinateBits(SInt value) {
  return value == 0 ? 0 : (UInt(GTL::gabs(value)) << 1);
}

static __forceinline UByte GFx_BitCountSInt(SInt x, SInt y) {
  return GBitsUtil::BitCount32(SignedCoordinateBits(x) |
                               SignedCoordinateBits(y));
}

// FUNCTION: 0x00946840
void GFxPathPacker::SetMoveTo(SInt xArg, SInt yArg, UInt numBitsArg) {
  Ax = Ex = xArg;
  Ay = Ey = yArg;
  if (numBitsArg > EdgesNumBits)
    EdgesNumBits = (UByte)numBitsArg;
  else if (numBitsArg == 0)
    EdgesNumBits = GTL::gmax(GFx_BitCountSInt(xArg, yArg), EdgesNumBits);
}
