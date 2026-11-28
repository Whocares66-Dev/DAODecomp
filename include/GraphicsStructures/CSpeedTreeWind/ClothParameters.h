// C++ requires this nested class to be defined in CSpeedTreeWind's body.
// Direct inclusion first loads the containing class; its scoped include emits
// the definition below.
#ifndef DAO_CSPEEDTREEWIND_CLOTH_PARAMETERS_SCOPE
#include "GraphicsStructures/CSpeedTreeWind.h"
#else
// The constructor 0x00A55E30 (plain ret, eax = this) zeroes ten floats at
// +0..+0x27 and copies the shared zero vector (a function-local static with its
// init guard at 0x00C1EF50) into +0x30..+0x38 (three floats; the
// 16-byte-aligned vector's fourth word is never written). +0x28..+0x2F are not
// touched by it. The nested class's own size is not proven: it lies inside
// CSpeedTreeWind (224 bytes, allocated at 0x00A57490's callers), between
// OscillationParameters and the instance array.
class ClothParameters
{
  public:
    float values[10];
    char padB8[8];
    ClothDirection direction;
    ClothParameters(); // 0x00A55E30
};
#endif
