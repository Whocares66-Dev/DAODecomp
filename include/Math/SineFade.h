#pragma once
// Math::SineFade: the 0x20-byte eased value CClientExoApp keeps as its time
// scale (+0x2BC). The constructor (inlined in CClientExoApp's,
// 0x005DC7D9..0x005DC809) zeroes duration, saved, elapsed, fraction and clears
// active; Advance 0x005CC4D0 is called once per frame by FrameUpdate with the
// frame step, SetTimeScale 0x005D81C0 starts a fade.
#include "FloatRamp.h"

namespace Math
{
struct SineFade : public FloatRamp
{
    using FloatRamp::ease;
    __forceinline SineFade() : FloatRamp(Uninitialized())
    {
        fraction = 0.0f;
        elapsed = 0.0f;
        duration = 0.0f;
        saved = 0.0f;
        active = false;
    }
    void Advance(float step);
};
} // namespace Math
