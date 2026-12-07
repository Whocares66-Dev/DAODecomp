#pragma once
// Angle: a free function (no this, no vftable, no RTTI); signature from the
// matched definition (src/*/0x004EDD70).
namespace Angle
{
float Wrap(float angle, float lo, float hi); // 0x004EDD70
}

// Free functions defined in Angle.cpp, declared here once for all users.
namespace Angle
{
float Wrap(float, float, float);
} // namespace Angle
