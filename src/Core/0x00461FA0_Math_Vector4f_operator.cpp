// LTCG: 0x00461FA0 is the out-of-line COMDAT copy of Math::Vector4f::operator=, which Math/Vector4f.h defines inline
// (a memcpy behind a self check). Most callers inline it under /Ob1; those that do not (LightManagerDefault::
// ChooseForMoving, CRoom::LoadRml, ReadPHYJoint) emit this copy. No file defines it out of line any more, so it is set
// aside for the whole-program build (dev/2026-11-23-math-types.md).
// FUNCTION: 0x00461FA0
#include "Math/Vector4f.h"
